
#pragma once
#include "Math.h"


class Camera
{
private:
	float _near = 0.1;
	float _far = 10000;
	float _FOV = 90.0f;
	float aspectRatio = 1;
	MathLib::Vec3f forward = MathLib::Vec3f(0,0,1); //Looking into the positive z axis.
	MathLib::Vec3f up = MathLib::Vec3f(0,1,0); //Up vector is in the positive y direction.
public:
	MathLib::Vec3f _worldPosiion = MathLib::Vec3f(0.0f,0.0f,0.0f);
	MathLib::Quaternion rotation;
	

	Camera() = default;

	MathLib::Mat4 CaculatePerpectiveMatrix() const {
		return MathLib::Mat4::PrespectiveMatrix(aspectRatio, _FOV, _near,_far);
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



	void RotateCamera(MathLib::Vec3f rotation) {
		
	}



};