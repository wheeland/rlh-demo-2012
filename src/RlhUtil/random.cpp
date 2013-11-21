#include "RlhUtil/random.h"
#include <climits>


#define A 1103515245
#define C 12345


namespace RlhUtil {


Random::Random(int seed) {
	this->seed = seed;
	curr = seed;
	generateNext();
}


void Random::generateNext() {
	curr = (unsigned int) (A*(curr + seed) + C);
}


unsigned int Random::getInt() {
	unsigned int c = curr;
	generateNext();
	return c;
}


float Random::getFloat(float min, float max) {
	unsigned int c = getInt();
	
	return min + c * (max-min) / UINT_MAX;
}


void Random::skip(int n) {
	while (n-- > 0)
		generateNext();
}

}
