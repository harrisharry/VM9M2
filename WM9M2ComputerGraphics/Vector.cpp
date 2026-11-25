#include "Vector.h"
using namespace MathLib;
//Vec3f definitions
Vec3f::Vec3f(const Vec4f& in) {

	this->x = in.x;
	this->y = in.y;
	this->z = in.z;
}
Vec3f Vec3f::operator-(const Vec4f& pVec) const {
	return Vec3f(x - pVec.x, y - pVec.y, z - pVec.z);
}

//Vec4f definitions

