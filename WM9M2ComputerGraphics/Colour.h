#pragma once


class Colour {
public:
	union {
		struct { float r, g, b, a; };
	};
	Colour() {
		r = 255;
		g = 255;
		b = 255;
		a = 255;

	}
	Colour(float rVal, float gVal, float bVal, float aVal) {
		r = rVal;
		g = gVal;
		b = bVal;
		a = aVal;
	}
	Colour(unsigned char rVal, unsigned char gVal, unsigned char bVal, unsigned char aVal) {
		r = rVal / 255;
		g = gVal / 255;
		b = bVal / 255;
		a = aVal / 255;
	}
	Colour operator+(const Colour& other) const {

		Colour result;
		result.r = r + other.r;
		result.g = g + other.g;
		result.b = b + other.b;
	
		return result;
	}
	Colour& operator+=(const Colour& other) {

		Colour result;
		result.r = r + other.r;
		result.g = g + other.g;
		result.b = b + other.b;


		*this = result;

		return *this;
	}
	Colour operator*(const Colour& other) const {

		Colour result;
		result.r = r * (other.r / 255);
		result.g = g * (other.g / 255);
		result.r = b * (other.b / 255);
	}
	Colour operator*(const float scalar) const {
		Colour result;
		result.r = r * scalar;
		result.g = g * scalar;
		result.b = b * scalar;

		return result;
	}
	Colour operator/(const float scalar) {
		Colour result;
		result.r = r / scalar;
		result.g = g / scalar;
		result.b = b / scalar;

		return result;
	}
};