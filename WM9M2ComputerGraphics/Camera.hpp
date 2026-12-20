
#pragma once
#include "Math.h"


class Camera
{
private:
	float _near = 0.1;
	float _far = 1000;
	float _FOV = 90.0f;
	float aspectRatio = 1;
	float _speed = 5.0f;
	MathLib::Vec3f forward = MathLib::Vec3f(0,0,1); //Looking into the positive z axis.
	MathLib::Vec3f up = MathLib::Vec3f(0,1,0); //Up vector is in the positive y direction.


	//Cameracontrols
	float totalXRotation = 0.0f;
	float maxXRotation = 75.0f; //Degrees. Should not exceed this value.


public:
	MathLib::Vec3f _worldPosiion = MathLib::Vec3f(0.0f,0.0f,0.0f);
	MathLib::Quaternion _rotation; //Encodes the cameras entire rotation.
	

	Camera() = default;
	Camera(MathLib::Vec3f startingPos) {
		_worldPosiion = startingPos;
	}

	MathLib::Mat4 CaculatePerpectiveMatrix() const {
		return MathLib::Mat4::PrespectiveMatrix(aspectRatio, _FOV, _near,_far);
	}
	void CalculateAspectRatio(unsigned int width, unsigned int height) {
		aspectRatio = width / height;
	}

	MathLib::Mat4 CalcualteViewMatrix() const {

		MathLib::Mat4 viewMatrix;

		MathLib::Vec3f position = _worldPosiion;
		//MathLib::Vec3f viewDir = (forward - position).normalize(); //Calculate the direction the camera is looking at.
		MathLib::Vec3f viewDir = forward;
		viewDir = viewDir.normalize();
		MathLib::Vec3f rightVector = MathLib::Cross(up,viewDir).normalize();
		MathLib::Vec3f upPrime = MathLib::Cross(viewDir,rightVector).normalize();

		viewMatrix[0] = rightVector.x;
		viewMatrix[1] = rightVector.y;
		viewMatrix[2] = rightVector.z;
		viewMatrix[3] = -MathLib::Dot(position, rightVector);

		viewMatrix[4] = upPrime.x;
		viewMatrix[5] = upPrime.y;
		viewMatrix[6] = upPrime.z;
		viewMatrix[7] = -MathLib::Dot(position, upPrime);

		viewMatrix[8] = viewDir.x;
		viewMatrix[9] = viewDir.y;
		viewMatrix[10] = viewDir.z;
		viewMatrix[11] = -MathLib::Dot(position, viewDir);

		viewMatrix[12] = 0;
		viewMatrix[13] = 0;
		viewMatrix[14] = 0;
		viewMatrix[15] = 1;

		return viewMatrix;


	}


	//Move the camera bsed on  its forward direction depending on the direction the player wants to go.
	//Results in camera movement relative to the cameras looking direction, not the global axis.
	void MoveCameraForward(float deltaTime) {
		_worldPosiion = _worldPosiion + forward * Speed() * deltaTime;
	}
	void MoveCameraBackward(float deltaTime) {
		_worldPosiion = _worldPosiion - forward * Speed() * deltaTime;
	}
	void MoveCameraLeft(float deltaTime) {
		MathLib::Vec3f rightVec = MathLib::Cross(forward,up);
		_worldPosiion = _worldPosiion + rightVec * Speed() * deltaTime;
	}
	void MoveCameraRight(float deltaTime) {
		MathLib::Vec3f rightVec = MathLib::Cross(up, forward);
		_worldPosiion = _worldPosiion + rightVec * Speed() * deltaTime;
	}
	void MoveCameraUp(float deltaTime) {
		_worldPosiion = _worldPosiion + up * Speed() * deltaTime;
	}
	void MoveCameraDown(float deltaTime) {
		_worldPosiion = _worldPosiion -  up * Speed() * deltaTime;
	}


	bool CheckXRotationClamped() {
		if (totalXRotation >= maxXRotation) { //If the total rotation is greater than max degrees (45).
			totalXRotation = maxXRotation; //Clamp the totalXRotation of the camera to that max.
			return true;
		}
		else if (totalXRotation <= -maxXRotation) { //Else if the total rotation is less than the negative max rotation in degrees.
			totalXRotation = -maxXRotation; //Clamp the totalXRotation of the camera to that -max.
			return true;
		}

		return false; //Didnt get clamped.
	}
	void RotateCamera(MathLib::Vec3f rotation) {
		
		totalXRotation += rotation.x;
		MathLib::Quaternion xRotation;

		if (!CheckXRotationClamped()) { //If it wasnt clamped, then we can rotate more. Else, dont rotate.
			xRotation = MathLib::Quaternion(MathLib::Vec3f(MathLib::ToRadians(rotation.x), 0, 0));
		}
		
		forward = MathLib::Vec3f(0,0,1);
		MathLib::Quaternion yRotation(MathLib::Vec3f(0,MathLib::ToRadians(rotation.y),0));

		_rotation = yRotation * _rotation * xRotation;
		_rotation = _rotation.Normalise();
		forward = _rotation.RotateVector(forward);
	}

	float Speed() {
		return _speed;
	}

};