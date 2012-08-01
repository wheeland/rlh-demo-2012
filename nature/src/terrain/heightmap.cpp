#include <terrain/heightmap.h>
#include <random.h>
#include <util.h>

#include <cmath>
#include <cstring>
#include <cfloat>
#include <cstdio>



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


HeightMap::~HeightMap() {
	delete[] data;
	delete[] normals;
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
	fa = new float[size*size];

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
	result->normals = 0;
	result->computeNormals();
	result->calculateHighLow();
	
	return result;
}



void HeightMap::applyModifier(HeightModifier modifier, void *params) {
	float newMin = FLT_MAX;
	float newMax = -FLT_MAX;
	
	for (int i = 0; i <= width; i++) {
		for (int j = 0; j <= height; j++) {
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
	float dist = fdist(x, y, info->x, info->y);
	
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

/*
void HeightMap::addElevation(float x1, float y1, float x2, float y2, float r, float max) {
	float centerDist = fdist(x1, y1, x2, y2);
	
	for (int i = 0; i <= width; i++) {
		for (int j = 0; j <= height; j++) {
			float dist = fdist(x1, y1, i, j) + fdist(x2, y2, i, j);
			float reldist = (dist-centerDist) / (2*r);
			float fac = exp(-reldist*reldist);
			at(i, j) *= 1 + fac;
		}
	}
	
	calculateHighLow();
}
*/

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


void HeightMap::computeNormals() {
	Vec3 *avgSquareNormals = new Vec3[width*height];
	
	for (int i = 0; i < width; i++) {
		for (int j = 0; j < height; j++) {
			Vec3 right(1, 0, at(i+1, j) - at(i, j));
			Vec3 up(0, 1, at(i, j+1) - at(i, j));
			Vec3 normal1 = right ^ up;
			
			Vec3 left(-1, 0, at(i, j+1) - at(i+1, j+1));
			Vec3 down(0, -1, at(i+1, j) - at(i+1, j+1));
			Vec3 normal2 = left ^ down;
			
			avgSquareNormals[j*width + i] = (normal1 + normal2).normalized();
		}
	}

	if (normals)
		delete[] normals;
	
	normals = new Vec3[(width+1) * (height+1)];
	for (int i = 0; i <= width; i++) {
		for (int j = 0; j <= height; j++) {
			Vec3 normal(0, 0, 0);
			
			if (i > 0 && j > 0)
				normal += avgSquareNormals[(j-1)*width + (i-1)];
			if (i > 0 && j < height)
				normal += avgSquareNormals[j*width + (i-1)];
			if (i < width && j > 0)
				normal += avgSquareNormals[(j-1)*width + i];
			if (i < width && j < height)
				normal += avgSquareNormals[j*width + i];
			
			normals[j*(width+1) + i] = normal.normalized();
		}
	}
	
	delete[] avgSquareNormals;
}


void HeightMap::calculateHighLow() {
	lowest = data[0];
	highest = data[0];
	int s = (width+1) * (height+1);

	for (int i = 0; i < s; i++) {
		if (data[i] < lowest)
			lowest = data[i];
		if (data[i] > highest)
			highest = data[i];
	}
}


void HeightMap::generateShadowMap(unsigned char *out, int size, Vec3 lightPos, Vec3 ambientColor, Vec3 diffuseColor) {
	
}
