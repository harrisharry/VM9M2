#pragma once
#include "MathCommon.h"
#include "Vector.h"

#include <string>
template <typename T>
static T lerp(const T a, const T b, float t)
{
	return a * (1.0f - t) + (b * t);
}


namespace MathLib {

	static float Dot(const Vec3f& vec1, const Vec3f& vec2)
	{
		return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
	}
	static Vec3f Cross(const Vec3f vec1, const Vec3f& vec2) {
		return Vec3f(vec1.v[1] * vec2.v[2] - vec1.v[2] * vec2.v[1],
			vec1.v[2] * vec2.v[0] - vec1.v[0] * vec2.v[2],
			vec1.v[0] * vec2.v[1] - vec1.v[1] * vec2.v[0]);
	}
	static float ToRadians(float degrees) {
		return degrees * (M_PI / 180);
	}
	static float ToDegrees(float radians) {
		return (180 / M_PI) * radians;
	}


	
	class Mat4 {
	public:
		union {
			float a[4][4];
			float m[16];
		};

		Mat4() {
			this->Identity();
		}
		void Identity() {

			for (int i = 0; i < 16; i++) {
				m[i] = 0;
			} //Make sure memory is initialised correctly.
			//Set identity.
			m[0] = 1;
			m[5] = 1;
			m[10] = 1;
			m[15] = 1;

			
		}
		float& operator[](int index) {
			return m[index];
		}
		Vec4f mul(const Vec4f& v)
		{
			return Vec4f(
				v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3],
				v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7],
				v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11],
				v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]);
		}
		Vec3f mulPoint(const Vec3f& v)
		{
			Vec3f v1 = Vec3f(
				(v.x * m[0] + v.y * m[1] + v.z * m[2]) + m[3],
				(v.x * m[4] + v.y * m[5] + v.z * m[6]) + m[7],
				(v.x * m[8] + v.y * m[9] + v.z * m[10]) + m[11]);
			return v1;
		}
		Vec4f mulPoint(const Vec4f v) {
			Vec4f v1 = Vec4f(
				(v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]),
				(v.x * m[4] + v.y * m[5] + v.z * m[6]  + v.w * m[7]),
				(v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11]),
				(v.x * m[12] + v.y * m[13]+ v.z * m[14] + v.w * m[15])
				);
			return v1;
		}
		Vec3f mulVec(const Vec3f& v)
		{
			return Vec3f(
				(v.x * m[0] + v.y * m[1] + v.z * m[2]),
				(v.x * m[4] + v.y * m[5] + v.z * m[6]),
				(v.x * m[8] + v.y * m[9] + v.z * m[10]));
		}
		Vec4f mulVec(const Vec4f& v) {
			return Vec4f(
				v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3],
				v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7],
				v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11],
				v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]);
		}
		Vec3f RotateX(const Vec3f& v, float angle) {
			Mat4 matrix;

			float cos = std::cos(angle);
			float sin = std::sin(angle);

			matrix[5] = cos;
			matrix[6] = sin;
			matrix[9] = -sin;
			matrix[10] = cos;

			return matrix.mulVec(v);
		}
	
		Vec3f RotateY(const Vec3f& v, float angle) {
			Mat4 matrix;
			float cos = std::cos(angle);
			float sin = std::sin(angle);

			matrix[0] = cos;
			matrix[2] = -sin;
			matrix[8] = sin;
			matrix[10] = cos;

			return matrix.mulVec(v);
		}
		Vec3f RotateZ(const Vec3f& v,float angle) {
			Mat4 matrix;

			angle = angle * M_PI / 180;
			float cos = std::cos(angle);
			float sin = std::sin(angle);

			matrix[0] = cos;
			matrix[1] = sin;
			matrix[4] = -sin;
			matrix[5] = cos;

			matrix.mulVec(v);

		}
		Mat4 mul(const Mat4& matrix) const
		{
			Mat4 ret;
			ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
			ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
			ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
			ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
			ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
			ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
			ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
			ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
			ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
			ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
			ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
			ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
			ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
			ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
			ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
			ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
			return ret;
		}
		Mat4 Transpose( Mat4& matrix) const {
			Mat4 reverse;

			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++)
				{
					reverse[i, j] = matrix[j,i];
				}
			}
			
			return reverse;
		}

		Mat4 invert()
		{
			Mat4 inv;
			inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
			inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
			inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
			inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
			inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
			inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
			inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
			inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
			inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
			inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
			inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
			inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
			inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
			inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
			inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
			inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
			float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
			if (det == 0) {
				// Handle this case
			}
			det = 1.0 / det;
			for (int i = 0; i < 16; i++) {
				inv[i] = inv[i] * det;
			}
			return inv;
		}
		Mat4& Scale(const float scale) {
			m[0] *= scale;
			m[5] *= scale;
			m[10] *= scale;

			return *this;
		}

		Mat4 operator* (const Mat4 matrix) {
			Mat4 ret;
			ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
			ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
			ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
			ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
			ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
			ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
			ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
			ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
			ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
			ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
			ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
			ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
			ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
			ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
			ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
			ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
			return ret;
		}
		static Mat4 PrespectiveMatrix(float aspect,float fov /*In degrees*/, float near, float far) {
			fov = ToRadians(fov);
			Mat4 matrix;


			matrix[0] = 1 / (aspect * std::tan(fov / 2));
			matrix[1] = 0;
			matrix[2] = 0;
			matrix[3] = 0;

			matrix[4] = 0;
			matrix[5] = 1 /( std::tan(fov / 2));
			matrix[6] = 0;
			matrix[7] = 0;

			matrix[8] = 0;
			matrix[9] = 0;
			matrix[10] = far / (far - near);
			matrix[11] = (-far * near) / (far - near);

			matrix[12] = 0;
			matrix[13] = 0;
			matrix[14] = 1;
			matrix[15] = 0;

			return matrix;
		}
		static Mat4 LookAt(MathLib::Vec3f from, MathLib::Vec3f to, MathLib::Vec3f up = MathLib::Vec3f(0,1,0)) {

			Mat4 mat;

			MathLib::Vec3f viewDir = (to - from);
			viewDir = viewDir.normalize();
			MathLib::Vec3f right = MathLib::Cross(up,viewDir);
			right = right.normalize();
			MathLib::Vec3f correctUp = MathLib::Cross(viewDir, right);
			correctUp = correctUp.normalize();

			mat[0] = right.x;
			mat[1] = right.y;
			mat[2] = right.z;
			mat[3] = -MathLib::Dot(from, right);

			mat[4] = correctUp.x;
			mat[5] = correctUp.y;
			mat[6] = correctUp.z;
			mat[7] = -MathLib::Dot(from, correctUp);

			mat[8] = viewDir.x;
			mat[9] = viewDir.y;
			mat[10] = viewDir.z;
			mat[11] = -MathLib::Dot(from,viewDir);

			mat[12] = 0;
			mat[13] = 0;
			mat[14] = 0;
			mat[15] = 1;

			return mat;
		}
		/// <summary>
		/// Converts a Vec3f representing scaling in the X,Y and Z axis in o a matrix to be used in matrix multiplication.
		/// </summary>
		/// <param name="scalar">A Vec3f, representing the scaling factors in the x,y and z in the respective vector component. </param>
		/// <returns>A matrix that represents the rotation of the Vec3f rotation. </returns>
		static Mat4 Scale(const Vec3f scalar)
		{
			Mat4 matrix;
			matrix[0] *= scalar.x;
			matrix[5] *= scalar.y;
			matrix[10] *= scalar.z;
			
			return matrix;
		}

		/// <summary>
		/// COnverts  a vec representing a translation to a 4x4 matrix..
		/// </summary>
		/// <param name="vec">Translation to be represented as a matrix. </param>
		/// <returns>An identity matrix with the specified translation set.</returns>
		static Mat4 Translate(const Vec3f vec) {
			Mat4 matrix;

			matrix[3] += vec.x;
			matrix[7] += vec.y;
			matrix[11] += vec.z;

			return matrix;
		}

		//bool operator==(Mat4 other) {
		//	for (int i = 0; i < 16; i++) {
		//		if (m[i] == other[i]) continue;
		//		return false;
		//	}

		//	return true;
		//}

	};


	//Representation of a vector.
	class SphericalCoord
	{
	private:

		//Constrain values that are inputed.
		void CheckInput() {
			
			if (_radius < 0) _radius = 1;

			if (_theta > M_PI) _theta = M_PI;
			else if (_theta < 0) _theta = 0;

			if (_phi > 2 * M_PI) _phi = 2 * M_PI;
			else if (_phi < 0) _phi = 0;
		}
	public:
		//Theta and phi in radians.
		float _theta, _phi, _radius;
		
		//Default constructor. Radius one, no direction.
		SphericalCoord() {

			_theta = 0;
			_phi = 0;
			_radius = 1;
		}
		SphericalCoord(float theta,float phi,float radius = 1.0f) { //Assume r is always 1.
			
			_theta = theta;
			_phi = phi;
			_radius = radius;
			CheckInput();
		}
		SphericalCoord(Vec3f vIn) {
			*this = FromVector3(vIn);
		}

		SphericalCoord FromVector3(Vec3f& vec) {
			_theta = std::acos(vec.z);
			_phi = std::atan2f(vec.y,vec.x);
		}
		Vec3f ToVector3() {
			Vec3f newVec;
			newVec.x = _radius * std::sin(_theta) * std::cos(_phi);
			newVec.y = _radius * std::sin(_theta) * std::sin(_phi);
			newVec.z = _radius * std::cos(_theta);
		}
	};

	//Represented 3D space / rotations that can be interpolated.
	class Quaternion
	{
		//D represents the scalar of the Quaternion.
	public:
		union
		{
			float q[4];
			struct {
				float a, b, c, d;
			};
		};

		Quaternion() {
			d = 1;
			a = 0;
			b = 0;
			c = 0;
		}
		Quaternion(float aValue,float bValue,float cValue,float dScalarValue) {
			a = aValue;
			b = bValue;
			c = cValue;
			d = dScalarValue;
		}
		Quaternion Normalise() {

			float mag = Magnitude();
			Quaternion result;
			result.d = d / mag;
			result.a = a / mag;
			result.b = b / mag;
			result.c = c / mag;

			return result;
		}
		//https://www.youtube.com/watch?v=bKd2lPjl92c Time stamp: 9:49
		/// <summary>
		/// Constructs a quaternion based on a Vec3f, representing axis and corresponding angle rotation for that axis in radians.
		/// </summary>
		/// <param name="v"></param>
		Quaternion(Vec3f v) {
			Quaternion qAlpha(std::sin(v.x * .5f),0,0, std::cos(v.x * .5f));
			Quaternion qBeta(0, std::sin(v.y * .5f),0, std::cos(v.y * .5f));
			Quaternion qGamma(0,0,std::sin(v.z * .5f), std::cos(v.z * .5f));

			*this = qAlpha * qBeta * qGamma;
		}
		Vec3f RotateVector(const Vec3f& v)  {
			Quaternion qVector(v.x,v.y,v.z,0); //Vector in form of a pure quaternion.
			Quaternion result = *this * qVector * this->Conjugate();
			
			return Vec3f(result.a,result.b, result.c);
		}

		float Magnitude() {
			return std::sqrt(Sqr(a) + Sqr(b) + Sqr(c) + Sqr(d));
		}
		Quaternion Conjugate() {
			Quaternion q;
			q.d = d;
			q.a = -a;
			q.b = -b;
			q.c = -c;

			return q;
		}
		Quaternion operator/(float value) {
			if (value == 0) return Quaternion(); //If value is 0, return identity quaternion.

			Quaternion result;
			result.d = d / value;
			result.a = a / value;
			result.b = b / value;
			result.c = c / value;

			return result;
		}
		Quaternion Inverse() {
			Quaternion conjugate = Conjugate();
			float magnitude = Magnitude();

			return conjugate / Sqr(magnitude);
		}
		/// <summary>
		/// Vector representing rotation in each axis. Given rotation in radians.
		/// </summary>
		/// <param name="vec1"></param>
		/// <returns></returns>
		Quaternion FromVec3(Vec3f& vec1) {
			return Quaternion(vec1);
		}
		Quaternion Rotate(const Quaternion& q) {
			Quaternion result = *this * q;


			return result;
		}
		//Rotates the quaternion based on 3 axis given 3 seperate angles.
		Quaternion Rotate(const Vec3f& v) {

			Quaternion quaternion(v);

			return *this * quaternion;
		}

		//Spherical Interpolation.
		Quaternion Slerp(Quaternion& other, float time) {

			Quaternion result;
			//Time must be between 0 and 1. Where 0 is the original rotation, 1 is the final rotation.

			Quaternion nQ1 = this->Normalise();
			Quaternion nQ2 = other.Normalise();
			////Clamp time between naught and 1.
			//if (time < 0) time = 0;
			//else if (time > 1) time = 1;

			float dotResult = nQ1.Dot(nQ2);
			if (dotResult < 0) {
				other *= -1;
				dotResult = -dotResult;
			}
			if (dotResult >= 0.999f)
			{
				result = *this * (1.0f - time) + other * time;
				
				return result.Normalise();
			}
			float theta = std::acos(dotResult);
			float sinTheta = sinf(theta);

			//Quaternion q = (*this * (std::sinf(theta * (1 - time)) / std::sin(theta))) + (other * (std::sinf(theta * time) / std::sinf(theta)));
			result = (*this * (std::sinf(theta * (1 - time)) / sinTheta)) + (other * (sinf(theta * time) / sinTheta));
			return result;
		}
		//Linear Interpolation.
		Quaternion Lerp(Quaternion& other, float time) {


		}
		float Dot(const Quaternion& other) {

			return d * other.d + a * other.a + b * other.b + c * other.c;
		}
		Quaternion operator+(const Quaternion& q1) {
			Quaternion result;
			result.d = d + q1.d;
			result.a = a + q1.a;
			result.b = b + q1.b;
			result.c = c + q1.c;

			return result;
		}
		Quaternion operator*(const Quaternion& q1) {
			Quaternion result;
			result.d = d * q1.d - a * q1.a - b * q1.b - c * q1.c;
			result.a = d * q1.a + a * q1.d + b * q1.c - c * q1.b;
			result.b = d * q1.b - a * q1.c + b * q1.d + c * q1.a;
			result.c = d * q1.c + a * q1.b - b * q1.a + c * q1.d;

			return result;
		}
		Quaternion operator*(const float value) {
			Quaternion result;
			result.d = d * value;
			result.a = a * value;
			result.b = b * value;
			result.c = c * value;

			return result;
		}
		Quaternion& operator *=(const float value){
			Quaternion result;
			result.d = d * value;
			result.a = a * value;
			result.b = b * value;
			result.c = c * value;

			*this = result;

			return *this;

		}
		Quaternion& operator*=(const Quaternion& q1) {
			Quaternion result;
			result.d = d * q1.d - a * q1.a - b * q1.b - c * q1.c;
			result.a = d * q1.a + a * q1.d + b * q1.c - c * q1.b;
			result.b = d * q1.b - a * q1.c + b * q1.d + c * q1.a;
			result.c = d * q1.c + a * q1.b - b * q1.a + c * q1.d;

			*this = result;

			return *this;
		}
		
		Quaternion operator/(Quaternion& q1) {
			return *this * q1.Inverse();
		}
		Quaternion& operator /=(float value)
		{
			Quaternion result;
			result.d = d / value;
			result.a = a / value;
			result.b = b / value;
			result.c = c / value;


			*this = result;

			return *this;
		}

		Mat4 ToMatrix() const  {
			float aa = a * a, ab = a * b, ac = a * c;
			float bb = b * b, bc = b * c, cc = c * c;
			float da = d * a, db = d * b, dc = d * c;
			Mat4 m;
			m[0] = 1 - 2 * (bb + cc); m[1] = 2 * (ab - dc); m[2] = 2 * (ac + db); m[3] = 0;
			m[4] = 2 * (ab + dc); m[5] = 1 - 2 * (aa + cc); m[6] = 2 * (bc - da); m[7] = 0;
			m[8] = 2 * (ac - db); m[9] = 2 * (bc + da); m[10] = 1 - 2 * (aa + bb); m[11] = 0;
			m[12] = m[13] = m[14] = 0; m[15] = 1;
			return m;
		}
	};

}