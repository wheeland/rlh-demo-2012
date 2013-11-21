#include "TerrainUtil/mathutil.h"

#include <cmath>

namespace MathUtil {

bool isPowerOf2(int num) {
	unsigned int i, bitcount = 0;
	for (i=0; i<sizeof(num)*8; i++)
		if (num & (1<<i))
			bitcount++;
	return (bitcount == 1);
}


float fdist(float x1, float y1, float x2, float y2) {
	float dx = x2-x1;
	float dy = y2-y1;
	return sqrt(dx*dx + dy*dy);
}


float fdist(float x1, float y1, float z1, float x2, float y2, float z2) {
	float dx = x2-x1;
	float dy = y2-y1;
	float dz = z2-z1;
	return sqrt(dx*dx + dy*dy + dz*dz);
}

float fclamp(float x, float min, float max) {
	return (x < min) ? min : ((x > max) ? max : x);
}

float fmax(float a, float b, float c) {
	return (a > b) ? ((a > c) ? a : c) : ((b > c) ? b : c);
}

float smoothstep(float t, float edge0, float edge1) {
	float x = fclamp((t - edge0) / (edge1 - edge0), 0.0f, 1.0f);
	return x * x * (3.0f - 2.0f * x);
}

}
