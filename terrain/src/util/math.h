#ifndef __UTIL_MATH_H__
#define __UTIL_MATH_H__


namespace Terrain {

class MathUtil {
	public:
		static bool isPowerOf2(int num);
		static float fdist(float x1, float y1, float x2, float y2);
		static float fdist(float x1, float y1, float z1, float x2, float y2, float z2);
		static float fclamp(float x, float min, float max);
};

}

#endif /* __UTIL_MATH_H__ */

