#pragma once
#include "Math.h"
#include <vector>
#include <map>
#include <minmax.h>




struct Bone
{
	std::string name;
	MathLib::Mat4 offset;
	int parentIndex;
};
struct Skeleton
{
	std::vector<Bone> bones;
	MathLib::Mat4 globalInverse;
};

struct AnimationFrame
{
	std::vector <MathLib::Vec3f> positions;
	std::vector <MathLib::Quaternion> rotations;
	std::vector <MathLib::Vec3f> scales;
};

struct Animated_Vertex
{
	MathLib::Vec3f pos;
	MathLib::Vec3f normal;
	MathLib::Vec4f tangent;
	float tu;
	float tv;
	unsigned int bonesIDs[4];
	float boneWeights[4];



};

class AnimationSequence
{
public:

	std::vector<AnimationFrame> frames;
	float ticksPerSecond;
	MathLib::Vec3f interpolate(MathLib::Vec3f p1, MathLib::Vec3f p2, float t) {
		return ((p1 * (1.0f - t)) + (p2 * t));
	}
	MathLib::Quaternion interpolate(MathLib::Quaternion q1, MathLib::Quaternion q2, float t) {
		return q1.Slerp(q2, t);
	}
	float Duration() {
		return ((float)frames.size() / ticksPerSecond);
	}

	void CalcFrame(float t, int& frame, float& interpolationFact)
	{
		interpolationFact = t * ticksPerSecond;
		frame = (int)floorf(interpolationFact);
		interpolationFact = interpolationFact - (float)frame;
		frame = min(frame, frames.size() - 1);
	}

	int NextFrame(int frame)
	{
		return min(frame + 1, frames.size() - 1);
	}

	MathLib::Mat4 interpolateBoneToGlobal(MathLib::Mat4* matrices, int baseFrame, float interpolationFact,
		Skeleton* skeleton, int boneIndex)
	{
		MathLib::Mat4 scale = MathLib::Mat4::Scale(interpolate(frames[baseFrame].scales[boneIndex],
			frames[NextFrame(baseFrame)].scales[boneIndex], interpolationFact));
		MathLib::Mat4 rotation = interpolate(frames[baseFrame].rotations[boneIndex],
			frames[NextFrame(baseFrame)].rotations[boneIndex], interpolationFact).ToMatrix();
		MathLib::Mat4 translation = MathLib::Mat4::Translate(interpolate(frames[baseFrame].positions[boneIndex],
			frames[NextFrame(baseFrame)].positions[boneIndex], interpolationFact));
		MathLib::Mat4 local = translation * rotation * scale;
		//MathLib::Mat4 local = scale * rotation * translation;
		if (skeleton->bones[boneIndex].parentIndex > -1)
		{
			MathLib::Mat4 global = matrices[skeleton->bones[boneIndex].parentIndex] * local;
			return global;
		}
		return local;
	}
};

class Animation
{

public:

	std::map<std::string,AnimationSequence> animations;
	Skeleton skeleton;
	void calcFrame(std::string name, float t, int& frame, float& interpolationFact) {
		animations[name].CalcFrame(t, frame, interpolationFact);
	}
	MathLib::Mat4 interpolateBoneToGlobal(std::string name, MathLib::Mat4* matrices, int baseFrame, float
		interpolationFact, int boneIndex) {
		return animations[name].interpolateBoneToGlobal(matrices,baseFrame,interpolationFact,&skeleton,boneIndex);
	}

	void CalcFinalTransforms(MathLib::Mat4* matrices)
	{
		for (int i = 0; i < skeleton.bones.size(); i++)
		{
			MathLib::Mat4 mat = matrices[i];
			matrices[i] = matrices[i] * skeleton.bones[i].offset * skeleton.globalInverse;
			//matrices[i] = skeleton.globalInverse * matrices[i] * skeleton.bones[i].offset;

		}


	}

};

class AnimationInstance
{
public:

	Animation* animation;
	std::string currentAnimation = "";
	float t = 0;
	MathLib::Mat4 matrices[256];

	void ResetAnimationTime()
	{
		t = 0;
	}
	bool AnimationFinished()
	{
		if (t > animation->animations[currentAnimation].Duration())
		{
			return true;
		}
		return false;
	}

	void Update(std::string name, float dt) {
		if (name == currentAnimation) {
			t += dt;
		}
		else {
			currentAnimation = name; t = 0;
		}
		if (AnimationFinished() == true) { ResetAnimationTime(); }
		int frame = 0;
		float interpolationFact = 0;
		animation->calcFrame(name, t, frame, interpolationFact);
		for (int i = 0; i < animation->skeleton.bones.size(); i++)
		{
			matrices[i] = animation->interpolateBoneToGlobal(name, matrices, frame, interpolationFact, i);
		}
		animation->CalcFinalTransforms(matrices); //When calculates it turns the matrix to the identity.
	}

};

class AnimationController {
	AnimationInstance instance;
	bool isPlaying = false;

public:
	AnimationController() = default;
	AnimationController(Animation* animation) {
		instance.animation = animation; //Make sure the instance has the correct animation data.
	}


	//Sets the new animation.
	void SetAnimation(Animation* animation) { //TODO: Allow a transition between the already set animation, and  the new one set.
		instance.animation = animation; //Change the animation.
		instance.ResetAnimationTime(); //Reset the animation timer.
	}
	void SetAnimationState(std::string animationState) {
		instance.currentAnimation = animationState;
	}
	void PlayAnimation() {
		isPlaying = true;
	}
	void StopAnimation() {
		isPlaying = false;
		instance.ResetAnimationTime(); //Make sure animation timer has been reset.
	}
	void Update(float deltaTime) { //Call to keep the animation progressing.
		if (!isPlaying) return; //If the animation isnt playing dotn update.
		instance.Update(instance.currentAnimation, deltaTime); //Always update the current animation.
	}
	const MathLib::Mat4* GetMatrices() {
		return instance.matrices;
	}
};