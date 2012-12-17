#include "heightmap.h"
#include "util/math.h"
#include "util/random.h"
#include "util/sdnoise1234.h"

#include <cmath>
#include <cfloat>
#include <cstdio>


namespace Terrain {


// size must be power of 2
HeightMap::HeightMap(int size) {
	if (!MathUtil::isPowerOf2(size)) {
		fprintf(stderr, "try to create HeightMap(%d): not a power of 2!\n", size);
	}
	
	_size = size;
	data = new float[(size+1) * (size+1)];
	normals = new Vec3[(size+1) * (size+1)];
	normalsComputed = false;
	
	// fill zero
	for (int i = 0; i < (size+1)*(size+1); i++)
		data[i] = 0.0f;
}


HeightMap::~HeightMap() {
	delete[] data;
	delete[] normals;
}


float &HeightMap::at(int x, int y) {
	if (x < 0) x = 0;
	if (x > _size) x = _size;
	if (y < 0) y = 0;
	if (y > _size) y = _size;
	return data[y*(_size+1)+x];
}


Vec3 HeightMap::normalAt(int x, int y) {
	if (!normalsComputed)
		computeNormals();
	return coordValid(x, y) ? normals[(y*(_size+1)+x)] : Vec3(0, 0, 1);
}


bool HeightMap::coordValid(int x, int y) {
	return (x >= 0 && y >= 0 && x <= _size && y <= _size);
}


void HeightMap::applyModifier(HeightModifier modifier, void *params) {
	float newMin = FLT_MAX;
	float newMax = -FLT_MAX;
	
	for (int i = 0; i <= _size; i++) {
		for (int j = 0; j <= _size; j++) {
			float &height = at(i, j);
			modifier(height, i, j, params);
			
			if (height < newMin)
				newMin = height;
			if (height > newMax)
				newMax = height;
		}
	}
	
	lowest = newMin;
	highest = newMax;
	computeNormals();
}


struct FlattenParams {
	float x;
	float y;
	float radius1;
	float radius2;
};


void HeightMap::modFlatten(float &height, int x, int y, void *params) {
	FlattenParams *info = (FlattenParams*) params;
	float dist = MathUtil::fdist(x, y, info->x, info->y);
	
	if (dist < info->radius1)
		return;
	
	if (dist < info->radius2) {
		float reldist = (dist - info->radius1) / (info->radius2 - info->radius1);
		reldist *= 2;
		height *= exp(-reldist*reldist);
		return;
	}
	
	height = 0;
}


struct ScaleParams {
	float oldLow;
	float newLow;
	float factor;
};

void HeightMap::modScale(float &height, int x, int y, void *params) {
	ScaleParams *sParams = (ScaleParams*) params;
	height = sParams->newLow + sParams->factor * (height - sParams->oldLow);
}


void HeightMap::flatten(float x, float y, float r1, float r2) {
	FlattenParams params;
	params.x = x;
	params.y = y;
	params.radius1 = r1;
	params.radius2 = r2;
	
	applyModifier(modFlatten, &params);
}


void HeightMap::scale(float low, float high) {
	ScaleParams params;
	params.oldLow = lowest;
	params.newLow = low;
	params.factor = (high-low) / (highest-lowest);

	applyModifier(modScale, &params);
}


void HeightMap::blur(int radius) {
	// build kernel
	float kernelTotal = 0.0f, *kernel = new float[radius+1];
	for (int i = 0; i <= radius; i++) {
		kernel[i] = exp(-i*i);
		kernelTotal += (i == 0) ? kernel[i] : 2.0f*kernel[i];
	}
	for (int i = 0; i <= radius; i++)
		kernel[i] /= kernelTotal;
	
	// apply horizontally to newly allocated array
	float *newData = new float[(_size+1) * (_size+1)];
	for (int x = 0; x <= _size; x++) {
		for (int y = 0; y <= _size; y++) {
			float &result = newData[x + (_size+1)*y];
			float blurTotal = kernel[0];
			
			result = at(x, y) * kernel[0];
			for (int i = 1; i <= radius; i++) {
				if (x + i <= _size) {
					result += at(x+i, y) * kernel[i];
					blurTotal += kernel[i];
				}
				if (x - i >= 0) {
					result += at(x-i, y) * kernel[i];
					blurTotal += kernel[i];
				}
			}
			
			result /= blurTotal;
		}
	}
	
	// apply vertically to original buffer
	for (int x = 0; x <= _size; x++) {
		for (int y = 0; y <= _size; y++) {
			float &result = at(x, y);
			float blurTotal = kernel[0];
			
			result = newData[x + (_size+1)*y] * kernel[0];
			for (int i = 1; i <= radius; i++) {
				if (y + i <= _size) {
					result += newData[x + (_size+1)*(y+i)] * kernel[i];
					blurTotal += kernel[i];
				}
				if (y - i >= 0) {
					result += newData[x + (_size+1)*(y-i)] * kernel[i];
					blurTotal += kernel[i];
				}
			}
			
			result /= blurTotal;
		}
	}
	
	delete kernel;
	delete newData;
}


void HeightMap::addNormalIfPossible(Vec3 &dest, Vec3 *normals, int i, int j) {
	if (i >= 0 && j >= 0 && i < _size && j < _size) {
		dest += normals[j*_size + i];
	}
}


void HeightMap::computeNormals() {
	Vec3 *avgSquareNormals = new Vec3[_size*_size];
	
	for (int i = 0; i < _size; i++) {
		for (int j = 0; j < _size; j++) {
			float h00 = at(i,j);
			float h01 = at(i,j+1);
			float h10 = at(i+1,j);
			float h11 = at(i+1,j+1);
			Vec3 right(1, 0, h10-h00);
			Vec3 up(0, 1, h01-h00);
			Vec3 normal1 = right ^ up;
			
			Vec3 left(-1, 0, h01-h11);
			Vec3 down(0, -1, h10-h11);
			Vec3 normal2 = left ^ down;
			
			avgSquareNormals[j*_size + i] = (normal1 + normal2);
			avgSquareNormals[j*_size + i].normalize();
		}
	}
	
	Vec3 *newNormals = new Vec3[(_size+1) * (_size+1)];
	for (int i = 0; i <= _size; i++) {
		for (int j = 0; j <= _size; j++) {
			Vec3 normal(0, 0, 0);
			
			for (int k = 0; k < 4; k++)
				addNormalIfPossible(normal, avgSquareNormals, i - (k%2), j - (k/2));
			
			normal.normalize();
			newNormals[j*(_size+1) + i] = normal;
		}
	}
	
	Vec3 *oldNormals = normals;
	normals = newNormals;
	delete oldNormals;
	
	normalsComputed = true;
	delete[] avgSquareNormals;
}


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


HeightMap *HeightMap::diamondSquare(int size, unsigned int seed, float heightScale, float h) {
	Random random(seed);
	int	i, j;
	int	stride;
	int	oddline;
	int subSize;
	float ratio, scale;

	if (!MathUtil::isPowerOf2(size) || (size==1)) {
		return NULL;
	}
	
	HeightMap *result = new HeightMap(size);
	float *fa = result->data;

	subSize = size;
	size++;

	ratio = (float) pow (2.f,(float)-h);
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
	
	result->applyModifier(modNothing, 0);
	
	return result;
}

HeightMap *HeightMap::fromNoise(int size, float phases, float seed, float maxHeight) {
	if (!MathUtil::isPowerOf2(size) || (size==1)) {
		return NULL;
	}
	
	HeightMap *result = new HeightMap(size);
	float *data = result->data;
	float mul = phases / size;
	
	for (int i = 0; i <= size; i++) {
		for (int j = 0; j <= size; j++) {
			data[i + j*(size+1)] = sdnoise3(i*mul, j*mul, seed, 0, 0, 0) * maxHeight;
		}
	}
	
	result->applyModifier(modNothing, 0);
	return result;
}


};
