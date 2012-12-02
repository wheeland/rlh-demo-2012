#include "heightmap.h"
#include "util/math.h"
#include "util/random.h"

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
	normals = new float[(size+1) * (size+1) * 3];
}


HeightMap::~HeightMap() {
	delete[] data;
	delete[] normals;
}


float &HeightMap::at(int x, int y) {
	return data[y*(_size+1)+x];
}


void HeightMap::getNormalAt(int x, int y, float *into) {
	float *ptr = &normals[(y*(_size+1)+x) * 3];
	into[0] = ptr[0];
	into[1] = ptr[1];
	into[2] = ptr[2];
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

/*
void HeightMap::addNormalIfPossible(float *dest, float *normals, int i, int j) {
	if (i >= 0 && j >= 0 && i < width && j < height) {
		float *ptr = normals[(j*size+i) * 3];
		dest += normals[j*width + i];
	}
}


void HeightMap::computeNormals() {
	osg::Vec3f *avgSquareNormals = new osg::Vec3f[width*height];
	
	for (int i = 0; i < width; i++) {
		for (int j = 0; j < height; j++) {
			float h00 = at(i,j);
			float h01 = at(i,j+1);
			float h10 = at(i+1,j);
			float h11 = at(i+1,j+1);
			osg::Vec3f right(1, 0, h10-h00);
			osg::Vec3f up(0, 1, h01-h00);
			osg::Vec3f normal1 = right ^ up;
			
			osg::Vec3f left(-1, 0, h01-h11);
			osg::Vec3f down(0, -1, h10-h11);
			osg::Vec3f normal2 = left ^ down;
			
			avgSquareNormals[j*width + i] = (normal1 + normal2);
			avgSquareNormals[j*width + i].normalize();
		}
	}

	if (normals)
		delete[] normals;
	
	normals = new osg::Vec3f[(width+1) * (height+1)];
	for (int i = 0; i <= width; i++) {
		for (int j = 0; j <= height; j++) {
			osg::Vec3f normal(0, 0, 0);
			
			for (int k = 0; k < 4; k++)
				addNormalIfPossible(normal, avgSquareNormals, i - (k%2), j - (k/2));
			
			normal.normalize();
			normals[j*(width+1) + i] = normal;
		}
	}
	
	delete[] avgSquareNormals;
}
*/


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
	
//	result->computeNormals();
	result->applyModifier(modNothing, 0);
	
	return result;
}


};
