#pragma once

#include "Mesh.h"
#include <vector>
#include <string>
#include "GEMLoader.h"
#include "Texture.hpp"

class AnimatedMesh
{
private:
	
	std::vector<Mesh*> meshes;
	Texture* texture; //Store its textures. Test for now is just a singular texture. Used when drawing mesh.
	Animation animation;
	MathLib::Mat4 modelMatrix;
	
	std::vector<std::string> textureFiles;


public:
	//Test for animation instance
	//AnimationInstance instance;


	void LoadMesh(std::string fileName, Core* core, TextureManager* manager) {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemAnimation;

		loader.load(fileName, gemmeshes, gemAnimation);

		for (int i = 0; i < gemmeshes.size(); i++)
		{
			std::vector<Animated_Vertex> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				GEMLoader::GEMAnimatedVertex gemV = gemmeshes[i].verticesAnimated[j];
				
				Animated_Vertex v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(Animated_Vertex));
				vertices.push_back(v);
			}

			//Get the texture names.
			textureFiles.emplace_back(gemmeshes[i].material.find("albedo").getValue());
			//Load the textures.
			texture = manager->CreateTexture(textureFiles[0]);
			Mesh* mesh = new Mesh(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		//Load animation data 
		for (int i = 0; i < gemAnimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemAnimation.bones[i].name;
			memcpy(&bone.offset, &gemAnimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemAnimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone); //Add the newly created bones to the
		}
		for (int i = 0; i < gemAnimation.animations.size(); i++)
		{
			std::string name = gemAnimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemAnimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemAnimation.animations[i].frames.size(); n++)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemAnimation.animations[i].frames[n].positions.size(); index++)
				{
					MathLib::Vec3f p;
					MathLib::Quaternion q;
					MathLib::Vec3f s;
					memcpy(&p, &gemAnimation.animations[i].frames[n].positions[index], sizeof(MathLib::Vec3f));
					frame.positions.push_back(p);
					memcpy(&q, &gemAnimation.animations[i].frames[n].rotations[index], sizeof(MathLib::Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemAnimation.animations[i].frames[n].scales[index], sizeof(MathLib::Vec3f));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			animation.animations.insert({ name, aseq });
		}
	}



	void Draw(Core* core) {
		for (int i = 0; i < meshes.size(); i++)
		{
			meshes[i]->Draw(core);
		}
	}
	Animation* GetAnimationData() {
		return &animation;
	}
	void Scale(float scale = 1)
	{
		modelMatrix.Scale(scale);
	}
	MathLib::Mat4 ModelMatrix() {
		return modelMatrix;
	}

	std::vector<std::string> GetTextureFileNames() {
		return textureFiles;
	}
};