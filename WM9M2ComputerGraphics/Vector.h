#pragma once
#include "MathCommon.h"
#include <string>
namespace MathLib
{
	//Forward decliration.
	class Vec3f;
	class Vec4f;

	class Vec2f
	{
		union {
			float v[2];
			float x, y;
		};
		Vec2f() {
			x = 0;
			y = 0;
		}
		Vec2f(float xVal, float yVal) {
			x = xVal;
			y = yVal;
		}
	};

	class Vec3f {
	public:
		//Two ways of accessing the same memory.
		union {
			float v[3]; //Can access and loop through like an array. 
			struct { float x, y, z; };
		};

		Vec3f() {
			this->x = 0;
			this->y = 0;
			this->z = 0;
		}
		Vec3f(float xVal, float yVal, float zVal)
		{
			this->x = xVal;
			this->y = yVal;
			this->z = zVal;
		}
		Vec3f(const Vec4f& in);


		float Length() {
			return std::sqrt(Sqr(v[0]) + Sqr(v[1]) + Sqr(v[2]));
		}
		float Length_2() {
			return Sqr(v[0]) + Sqr(v[1]) + Sqr(v[2]);
		}
		Vec3f normalize()
		{
			float len = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
			return Vec3f(x * len, y * len, z * len);
		}
		float normalize_GetLength()
		{
			float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
			float len = 1.0f / length;
			v[0] *= len; v[1] *= len; v[2] *= len;
			return length;
		}
		float Dot(const Vec3f& pVec) const
		{
			return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2];
		}
		Vec3f Cross(const Vec3f& v1)
		{
			return Vec3f(v1.v[1] * v[2] - v1.v[2] * v[1],
				v1.v[2] * v[0] - v1.v[0] * v[2],
				v1.v[0] * v[1] - v1.v[1] * v[0]);
		}

		Vec3f Max(const Vec3f& v1, const Vec3f& v2)
		{
			return Vec3f(std::fmaxf(v1.v[0], v2.v[0]),
				fmaxf(v1.v[1], v2.v[1]),
				fmaxf(v1.v[2], v2.v[2]));
		}
		float Max() const
		{
			return fmaxf(x, fmaxf(y, z));
		}

		Vec3f operator +(const Vec3f& pVec) const
		{
			return Vec3f(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2]);
		}
		Vec3f& operator +=(const Vec3f& pVec)
		{
			v[0] += pVec.v[0];
			v[1] += pVec.v[1];
			v[2] += pVec.v[2];
			return *this;
		}
		Vec3f operator *(const Vec3f& pVec) const
		{
			return Vec3f(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2]);
		}
		Vec3f operator *(const float val) const
		{
			return Vec3f(v[0] * val, v[1] * val, v[2] * val);
		}
		Vec3f operator - () const
		{
			return Vec3f(-v[0], -v[1], -v[2]);
		} //Reverses the vector
		Vec3f operator -(const Vec3f& pVec) const
		{
			return Vec3f(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2]);
		}
		Vec3f operator-(const Vec4f& pVec) const;
		//Vec3f operator *(float scalar) const {
		//	return Vec3f(v[0] * scalar, v[1] * scalar, v[2] * scalar);
		//}
		Vec3f operator /(float scalar) const {
			return Vec3f(v[0] / scalar, v[1] / scalar, v[2] / scalar);
		}
		Vec3f& operator -=(Vec3f& pVec) {

			this->x - pVec.x;
			this->y - pVec.y;
			this->z - pVec.z;
			return *this;
		}

		bool operator ==(const Vec3f& other) const {
			//If all components are the same as their respected other component, they are equal. 
			return x == other.x && y == other.y && z == other.z;
		}
		bool operator !=(const Vec3f& other) const {

			return  !(*this == other);
		}
	};
	
	class Vec4f {

	public:
		union {
			float v[4];
			struct { float x, y, z, w; };
		};

		Vec4f() {
			this->x = 0;
			this->y = 0;
			this->z = 0;
			this->w = 0;
		}
		Vec4f(float x,
			float y,
			float z,
			float w) {
			this->x = x;
			this->y = y;
			this->z = z;
			this->w = w;
		}
		Vec4f(Vec3f inVec) {
			this->x = inVec.x;
			this->y = inVec.y;
			this->z = inVec.z;
			this->w = 0;
		}
		Vec4f operator*(const float scalar) {
			return Vec4f(x * scalar, y * scalar, z * scalar, w * 200);
		}
		Vec4f operator/(const float value) {
			if (value == 0) return Vec4f(x,y,z,w); //If 0, just return a copy.
			float inverse = 1 / value; //Multiplicative inverse.
			return Vec4f(x * inverse, y * inverse, z * inverse, w * inverse);


		}
		Vec4f& operator/=(const float value) {
			//Divide by value and assign for each value x,y,z,w.
			x /= value;
			y /= value;
			z /= value;
			w /= value;

			return *this;
		}
		Vec4f operator -(Vec4f& vec) {
			Vec4f result;
			result.x = x - vec.x;
			result.y = y - vec.y;
			result.z = z - vec.z;
			result.w = w - vec.w;

			return result;
		}
		Vec4f Normalise() {
			float len = 1 / std::sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3]);

			return Vec4f(x * len, y * len, z * len, w * len);
		}
		Vec4f DivideByW() {
			if (w == 0) { return *this; }
			return Vec4f(x / w, y / w, z / w, w);
		}
		std::string To_String() {
			std::string string = "";
			string = std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ", " + std::to_string(w);
			return string;
		}

	};

}