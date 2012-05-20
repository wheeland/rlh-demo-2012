#include "heightmap.h"
#include "random.h"
#include "util.h"

#include <cmath>
#include <cstring>
#include <cfloat>



static float avgDiamondVals (int i, int j, int stride, int size, int subSize, float *fa) {
	if (i == 0)
	return (float) ((fa[(i*size) + j-stride] +
			 fa[(i*size) + j+stride] +
			 fa[((subSize-stride)*size) + j] +
			 fa[((i+stride)*size) + j]) * .25f);
	else if (i == size-1)
	return (float) ((fa[(i*size) + j-stride] +
			 fa[(i*size) + j+stride] +
			 fa[((i-stride)*size) + j] +
			 fa[((0+stride)*size) + j]) * .25f);
	else if (j == 0)
	return (float) ((fa[((i-stride)*size) + j] +
			 fa[((i+stride)*size) + j] +
			 fa[(i*size) + j+stride] +
			 fa[(i*size) + subSize-stride]) * .25f);
	else if (j == size-1)
	return (float) ((fa[((i-stride)*size) + j] +
			 fa[((i+stride)*size) + j] +
			 fa[(i*size) + j-stride] +
			 fa[(i*size) + 0+stride]) * .25f);
	else
	return (float) ((fa[((i-stride)*size) + j] +
			 fa[((i+stride)*size) + j] +
			 fa[(i*size) + j-stride] +
			 fa[(i*size) + j+stride]) * .25f);
}


static float avgSquareVals (int i, int j, int stride, int size, float *fa) {
	return (float) ((fa[((i-stride)*size) + j-stride] +
			 fa[((i-stride)*size) + j+stride] +
			 fa[((i+stride)*size) + j-stride] +
			 fa[((i+stride)*size) + j+stride]) * .25f);
}


static int powerOf2 (int size) {
	unsigned int i, bitcount = 0;

	for (i=0; i<sizeof(int)*8; i++)
		if (size & (1<<i))
			bitcount++;
	return (bitcount == 1);
}


bool HeightMap::coordValid(int x, int y) {
	return (x >= 0 && y >= 0 && x <= width && y <= height);
}


HeightMap *HeightMap::diamondSquare(int size, unsigned int seed, float heightScale, float h) {
	Random random(seed);
	int	i, j;
	int	stride;
	int	oddline;
	int subSize;
	float ratio, scale;
	float *fa;
	HeightMap *result;

	if (!powerOf2(size) || (size==1)) {
		return 0;
	}

	subSize = size;
	size++;
	fa = new float[size*size*sizeof(float)];

	ratio = (float) pow (2.,-h);
	scale = heightScale * ratio;

	stride = subSize / 2;
	fa[(0*size)+0] =
	  fa[(subSize*size)+0] =
		fa[(subSize*size)+subSize] =
		  fa[(0*size)+subSize] = 0.f;
	
	while (stride) {
		for (i=stride; i<subSize; i+=stride) {
			for (j=stride; j<subSize; j+=stride) {
				fa[(i * size) + j] = scale * random.getFloat(-0.5f, 0.5f) +
					avgSquareVals (i, j, stride, size, fa);
				j += stride;
			}
			i += stride;
		}

		oddline = 0;
		for (i=0; i<subSize; i+=stride) {
			oddline = (oddline == 0);
			for (j=0; j<subSize; j+=stride) {
				if ((oddline) && !j) j+=stride;

				fa[(i * size) + j] =
					scale * random.getFloat(-0.5f, 0.5f) +
					avgDiamondVals (i, j, stride, size, subSize, fa);

				if (i==0)
					fa[(subSize*size) + j] = fa[(i * size) + j];
				if (j==0)
					fa[(i*size) + subSize] = fa[(i * size) + j];

				j+=stride;
			}
		}

		scale *= ratio;
		stride >>= 1;
	}
	
	result = new HeightMap();
	result->width = subSize;
	result->height = subSize;
	result->data = fa;
	
	return result;
}


void HeightMap::addElevation(float x1, float y1, float x2, float y2, float r, float max) {
	float centerDist = fdist(x1, y1, x2, y2);
	
	for (int i = 0; i <= width; i++) {
		for (int j = 0; j <= height; j++) {
			float dist = fdist(x1, y1, i, j) + fdist(x2, y2, i, j);
			float reldist = (dist-centerDist) / (2*r);
			float fac = exp(-reldist*reldist);
			at(i, j) *= fac;
		}
	}
}


void HeightMap::scale(float low, float high) {
	float min = FLT_MAX;
	float max = -FLT_MAX;
	int s = (width+1) * (height+1);

	for (int i = 0; i < s; i++) {
		if (data[i] < min)
			min = data[i];
		if (data[i] > max)
			max = data[i];
	}
	
	float range = max-min;
	float desiredRange = high-low;
	float d = desiredRange / range;

	for (int i = 0; i < s; i++) {
		data[i] = low + d * (data[i] - min);
	}
}

