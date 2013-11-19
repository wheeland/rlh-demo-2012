#include "vec3.h"
#include <cmath>


Vec3::Vec3() {
	x = y = z = 0;
}


Vec3::Vec3(float X, float Y, float Z) {
	x = X;
	y = Y;
	z = Z;
}


Vec3 Vec3::operator+(const Vec3& v) const {
	return Vec3(x + v.x, 
				  y + v.y, 
				  z + v.z);
}


Vec3 Vec3::operator-(const Vec3& v) const {
	return Vec3(x - v.x, 
				  y - v.y, 
				  z - v.z);
}


Vec3 Vec3::operator*(float scale) const {
	return Vec3(scale * x,
				  scale * y,
				  scale * z);
}


Vec3 Vec3::operator-() const {
	return Vec3(-x, -y, -z);
}


Vec3 Vec3::operator^(const Vec3& b) const {
	return Vec3(y*b.z - z*b.y,
				z*b.x - x*b.z,
				x*b.y - y*b.x);
}


float Vec3::operator*(const Vec3& b) const {
	return x*b.x + y*b.y + z*b.z;
}


void Vec3::operator+=(const Vec3& v) {
	x += v.x;
	y += v.y;
	z += v.z;
}


void Vec3::operator-=(const Vec3& v) {
	x -= v.x;
	y -= v.y;
	z -= v.z;
}


void Vec3::operator*=(float scale) {
	x *= scale;
	y *= scale;
	z *= scale;
}


Vec3 Vec3::normalized() const {
	const float len = length();
	if (len == 0)
		return Vec3(0,0,0);

	return operator*(1/len);
}


bool Vec3::normalize() {
	const float len = length();
	if (len == 0)
		return false;

	operator*=(1/len);
	return true;
}


float Vec3::length() const {
	return ::sqrt(lengthSquared());
}


float Vec3::lengthSquared() const {
	return x*x + y*y + z*z;
}


Vec3 operator*(float scale, const Vec3& v) {
	return v * scale;
}

