#ifndef __RLH_UTIL_VEC3__
#define __RLH_UTIL_VEC3__


#include <cmath>


namespace RlhUtil {


class Vec3 {
	public:
		float x;
		float y;
		float z;

		inline Vec3() : x(0.0f), y(0.0f), z(0.0f) {};
		inline Vec3(float _x, float _y, float _z = 0) : x(_x), y(_y), z(_z) {};

		inline Vec3 operator+(const Vec3 &b) const { 
			return Vec3(x+b.x, y+b.y, z+b.z);
		};
	
		inline Vec3 operator-(const Vec3 &b) const {
			return Vec3(x-b.x, y-b.y, z-b.z);
		};
	
		inline Vec3 operator*(float f) const {
			return Vec3(x*f, y*f, z*f);
		};
	
		friend inline Vec3 operator*(float f, const Vec3 &v) {
			return Vec3(v.x*f, v.y*f, v.z*f);
		};
	
		inline Vec3 operator-() const {
			return Vec3(-x, -y, -z);
		};
	
		inline Vec3 operator^(const Vec3 &b) const {
			return Vec3(y*b.z - z*b.y,
						z*b.x - x*b.z,
						x*b.y - y*b.x);
		};
	
		inline float operator*(const Vec3 &b) const {
			return x*b.x + y*b.y + z*b.z;
		};

		inline void operator+=(const Vec3 &b) {
			x += b.x;
			y += b.y;
			z += b.z;
		};
	
		inline void operator-=(const Vec3 &b) {
			x -= b.x;
			y -= b.y;
			z -= b.z;
		};
	
		inline void operator*=(float f) {
			x *= f;
			y *= f;
			z *= f;
		};

		Vec3 normalized() const {
			const float len = length();
			return (len == 0) ? Vec3(0,0,0) : operator*(1.0/len);
		}

		bool normalize() {
			const float len = length();
			if (len == 0.0)
				return false;
			operator*=(1.0/len);
			return true;
		};
	
		inline float lengthSquared() const {
			return x*x + y*y + z*z;
		};
	
		inline float length() const {
			return sqrt(lengthSquared());
		};
};

}


#endif /* __RLH_UTIL_VEC3__ */
