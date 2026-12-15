#pragma once 
#include "Math.h"

class Light { //Directional light.
public:

	MathLib::Vec3f _lightDirection;
	MathLib::Vec3f colour = MathLib::Vec3f(1,1,1);
	float intensity;

	Light() {

	}
	Light(MathLib::Vec3f dir, float intens = 1.0f) {
		_lightDirection = dir;
		intensity = intens;
	}
};
