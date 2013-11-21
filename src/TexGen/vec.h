#ifndef __TEXGEN_VEC_H__
#define __TEXGEN_VEC_H__

#include <string>
#include <sstream>
#include <cstdio>
#include <cstdarg>

#include "RlhUtil/random.h"

namespace TexGen {

void dbgPrint(const char *fmt, ...) {
	char buf[4096];
	va_list args;
	va_start(args, fmt);
		vsprintf(buf, fmt, args);
	va_end(args);
	printf("%s", buf);
	fflush(stdout);
};

// Traits struct
template <class Type>
struct TypeTraits {};

// Actual Traits for Float
template <>
struct TypeTraits<float> {
	typedef float BigType;
	static inline float max() { return 1.0f; };
	static inline float mul(float a, float b) { return a*b; };
	static unsigned char toByte(float a) {
		float r = (a < 0.0f) ? 0.0f : ((a > 1) ? 1.0f : a);
		return (unsigned char) (r*255.f);
	};
	static inline float fromByte(unsigned char b) { return b/255.f; };
	static inline float rand(RlhUtil::Random &r, float min = 0.0f, float max = 1.0f) {
		return r.getFloat(min, max);
	};
};

// Actual Traits for Double
template <>
struct TypeTraits<double> {
	typedef double BigType;
	static inline double max() { return 1.0; };
	static inline double mul(float a, float b) { return a*b; };
	static unsigned char toByte(double a) {
		double r = (a < 0.0) ? 0.0 : ((a > 1.0) ? 1.0 : a);
		return (unsigned char) (r*255.0);
	};
	static inline double fromByte(unsigned char b) { return b/255.0; };
	static inline double rand(RlhUtil::Random &r, double min = 0.0, double max = 1.0) {
		return (double) r.getFloat(min, max);
	};
};

// Actual Traits for Byte
template <>
struct TypeTraits<unsigned char> {
	typedef int BigType;
	static inline unsigned char max() { return 255; };
	static inline unsigned char mul(unsigned char a, unsigned char b) { return (a*b)/255; };
	static inline unsigned char toByte(unsigned char a) { return a; };
	static inline unsigned char fromByte(unsigned char b) { return b; };
	static inline unsigned char rand(RlhUtil::Random &r, unsigned char min = 0, unsigned char max = 255) {
		return (unsigned char) r.getInt(min, max); 
	};
};

// Vector of specified dimension, holding values
template <unsigned int Dim,class Type>
class VecType {
	protected:
		Type _vals[Dim];
		
	public:
		inline Type operator[](unsigned int i) const {
			return (i < Dim) ? _vals[i] : 0;
		};
		
		std::string str() const {
			std::stringstream stream("(", std::stringstream::out | std::stringstream::ate);
			stream << _vals[0];
			for (int i = 1; i < Dim; i++)
				stream << "," << _vals[i];
			stream << ")";
			return stream.str();
		};
};

// 1D-vector
template <class Type>
class Vec1 : public VecType<1,Type> {
	public:
		Vec1(Type t) {
			Vec1::_vals[0] = t;
		};
};

// 2D-vector
template <class Type>
class Vec2 : public VecType<2,Type> {
	public:
		Vec2(Type t1, Type t2) {
			Vec2::_vals[0] = t1;
			Vec2::_vals[1] = t2;
		};
};

// 3D-vector
template <class Type>
class Vec3 : public VecType<3,Type> {
	public:
		Vec3(Type t1, Type t2, Type t3) {
			Vec3::_vals[0] = t1;
			Vec3::_vals[1] = t2;
			Vec3::_vals[2] = t3;
		};
		
		Vec3 operator*(float fac) {
			Vec3 result(*this);
			for (int i = 0; i < 3; i++)
				result._vals[i] *= fac;
			return result;
		};
		Vec3 operator/(float fac) { return operator*(1.0f / fac); };
};

// 4D-vector
template <class Type>
class Vec4 : public VecType<4,Type> {
	public:
		Vec4(Type t1, Type t2, Type t3, Type t4 = TypeTraits<Type>::max()) {
			Vec4::_vals[0] = t1;
			Vec4::_vals[1] = t2;
			Vec4::_vals[2] = t3;
			Vec4::_vals[3] = t4;
		};
};

}

#endif /* __TEXGEN_VEC_H__ */
