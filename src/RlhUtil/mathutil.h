#ifndef __RLH_UTIL_MATH_H__
#define __RLH_UTIL_MATH_H__


struct MathUtil {

	static bool isPowerOf2(unsigned int num) {
		unsigned int i, bitcount = 0;
		for (i=0; i<sizeof(num)*8; i++)
			if (num & (1<<i))
				bitcount++;
		return (bitcount == 1);
	}

	template <class T>
	static T dist(T x1, T y1, T x2, T y2) {
		T dx = x2-x1;
		T dy = y2-y1;
		return sqrt(dx*dx + dy*dy);
	}

	template <class T>
	static T dist(T x1, T y1, T z1, T x2, T y2, T z2) {
		T dx = x2-x1;
		T dy = y2-y1;
		T dz = z2-z1;
		return sqrt(dx*dx + dy*dy + dz*dz);
	}

	template <class T>
	static T clamp(T x, T min, T max) {
		return (x < min) ? min : ((x > max) ? max : x);
	}

	template <class T>
	static T max(T a, T b, T c) {
		return (a > b) ? ((a > c) ? a : c) : ((b > c) ? b : c);
	}

	template <class T>
	static T smoothstep(T t, T edge0 = 0, T edge1 = 1) {
		T x = MathUtil::clamp((t - edge0) / (edge1 - edge0), 0.0f, 1.0f);
		return x * x * (3.0f - 2.0f * x);
	}

	template <class T>
	static T doublesmoothstep(T t, T x1, T x2, T x3, T x4) {
		if (t < x2) return smoothstep(t, x1, x2);
		if (t < x3) return 1.0f;
		return smoothstep(t, x4, x3);
	}
	
};


#endif /* __RLH_UTIL_MATH_H__ */
