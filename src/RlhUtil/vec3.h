#ifndef __RLH_UTIL_VEC3__
#define __RLH_UTIL_VEC3__


#include <cmath>


namespace RlhUtil {


template <class T>
class Vec3t {
	public:
		T x;
		T y;
		T z;

		inline Vec3t() : x(0.0f), y(0.0f), z(0.0f) {};
		inline Vec3t(T _x, T _y, T _z = 0) : x(_x), y(_y), z(_z) {};

		inline Vec3t<T> operator+(const Vec3t<T> &b) const { 
			return Vec3t<T>(x+b.x, y+b.y, z+b.z);
		};
	
		inline Vec3t<T> operator-(const Vec3t<T> &b) const {
			return Vec3t<T>(x-b.x, y-b.y, z-b.z);
		};
	
		inline Vec3t<T> operator*(T f) const {
			return Vec3t<T>(x*f, y*f, z*f);
		};
	
		friend inline Vec3t<T> operator*(T f, const Vec3t<T> &v) {
			return Vec3t<T>(v.x*f, v.y*f, v.z*f);
		};
	
		inline Vec3t<T> operator-() const {
			return Vec3t<T>(-x, -y, -z);
		};
	
		inline Vec3t<T> operator^(const Vec3t<T> &b) const {
			return Vec3t<T>(y*b.z - z*b.y,
						z*b.x - x*b.z,
						x*b.y - y*b.x);
		};
	
		inline T operator*(const Vec3t<T> &b) const {
			return x*b.x + y*b.y + z*b.z;
		};

		inline void operator+=(const Vec3t<T> &b) {
			x += b.x;
			y += b.y;
			z += b.z;
		};
	
		inline void operator-=(const Vec3t<T> &b) {
			x -= b.x;
			y -= b.y;
			z -= b.z;
		};
	
		inline void operator*=(T f) {
			x *= f;
			y *= f;
			z *= f;
		};

		Vec3t<T> normalized() const {
			const T len = length();
			return (len == 0) ? Vec3t<T>(0,0,0) : operator*(1.0/len);
		}

		bool normalize() {
			const T len = length();
			if (len == 0.0)
				return false;
			operator*=(1.0/len);
			return true;
		};
	
		inline T lengthSquared() const {
			return x*x + y*y + z*z;
		};
	
		inline T length() const {
			return sqrt(lengthSquared());
		};
};

typedef Vec3t<float> Vec3;
typedef Vec3t<float> Vec3f;
typedef Vec3t<double> Vec3d;

}


#endif /* __RLH_UTIL_Vec3t<T>__ */
