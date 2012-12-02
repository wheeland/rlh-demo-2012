#include "util/math.h"

#include <math.h>

namespace Terrain {

bool MathUtil::isPowerOf2(int num) {
	unsigned int i, bitcount = 0;
	for (i=0; i<sizeof(num)*8; i++)
		if (num & (1<<i))
			bitcount++;
	return (bitcount == 1);
}


float MathUtil::fdist(float x1, float y1, float x2, float y2) {
	float dx = x2-x1;
	float dy = y2-y1;
	return sqrt(dx*dx + dy*dy);
}


float MathUtil::fdist(float x1, float y1, float z1, float x2, float y2, float z2) {
	float dx = x2-x1;
	float dy = y2-y1;
	float dz = z2-z1;
	return sqrt(dx*dx + dy*dy + dz*dz);
}

float MathUtil::fclamp(float x, float min, float max) {
	return (x < min) ? min : ((x > max) ? max : x);
}

}
