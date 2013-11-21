#ifndef __UTIL_MATH_H__
#define __UTIL_MATH_H__


namespace MathUtil {
	bool isPowerOf2(int num);
	float fdist(float x1, float y1, float x2, float y2);
	float fdist(float x1, float y1, float z1, float x2, float y2, float z2);
	float fclamp(float x, float min, float max);
	float fmax(float a, float b, float c);
	float smoothstep(float t, float edge0 = 0.0f, float edge1 = 1.0f);
}

#endif /* __UTIL_MATH_H__ */

