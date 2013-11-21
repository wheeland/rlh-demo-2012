#include "heightmap.h"

#include "RlhUtil/mathutil.h"
#include "RlhUtil/random.h"
#include "RlhUtil/sdnoise1234.h"
#include "RlhUtil/array2d.h"

#include <cmath>
#include <cfloat>
#include <cstdio>


static float getNoise(float x, float y, float factor, int seed, float ofs = 0.0f, bool normed = false) {
	float result = sdnoise3(ofs + x * factor, ofs + y * factor, seed, 0, 0, 0);
	return normed ? (0.5f + 0.5f * result) : result;
}


namespace Terrain {


// size must be power of 2
HeightMap::HeightMap(int size, float totalSize) {
	if (!MathUtil::isPowerOf2(size)) {
		fprintf(stderr, "try to create HeightMap(%d): not a power of 2!\n", size);
	}
	
	_size = size;
	data = new float[(size+1) * (size+1)];
	normals = new Vec3[(size+1) * (size+1)];
	normalsComputed = false;
	scaleFactor = totalSize / size;
	
	// fill zero
	for (int i = 0; i < (size+1)*(size+1); i++)
		data[i] = 0.0f;
}


HeightMap::~HeightMap() {
	delete[] data;
	delete[] normals;
}


float& HeightMap::at(int x, int y) {
	if (x < 0) x = 0;
	if (x > _size) x = _size;
	if (y < 0) y = 0;
	if (y > _size) y = _size;
	return data[y*(_size+1)+x];
}


float HeightMap::at(int x, int y) const {
	if (x < 0) x = 0;
	if (x > _size) x = _size;
	if (y < 0) y = 0;
	if (y > _size) y = _size;
	return data[y*(_size+1)+x];
}


const Vec3& HeightMap::normalAt(int x, int y) const {
	if (!normalsComputed)
		computeNormals();
		
	if (x < 0) x = 0;
	if (x > _size) x = _size;
	if (y < 0) y = 0;
	if (y > _size) y = _size;
	
	return normals[(y*(_size+1)+x)];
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
	float dist = MathUtil::dist((float)x, (float)y, info->x, info->y);
	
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


void HeightMap::erode(const ErosionParameters &params, unsigned int iterations) {
	RlhUtil::Array2D<float> kR(_size+1, _size+1);
	RlhUtil::Array2D<float> kS(_size+1, _size+1);
	RlhUtil::Array2D<float> kE(_size+1, _size+1);
	RlhUtil::Array2D<float> kC(_size+1, _size+1);
	
	// fill 2D arrays with given values
	for (unsigned int i = 0; i <= _size; i++) {
		for (unsigned int j = 0; j <= _size; j++) {
			kR.at(i,j) = params.getRain(i*scaleFactor, j*scaleFactor);
			kR.at(i,j) = params.getSolubility(i*scaleFactor, j*scaleFactor);
			kE.at(i,j) = params.getEvaporation(i*scaleFactor, j*scaleFactor);
			kC.at(i,j) = params.getSedimentCapacity(i*scaleFactor, j*scaleFactor);
		}
	}
	
	// water and sediment maps for each cell
	RlhUtil::Array2D<float> water(_size+1, _size+1, 0.0f);
	RlhUtil::Array2D<float> sediment(_size+1, _size+1, 0.0f);
	
	// delta for each iteration
	RlhUtil::Array2D<float> dWater(_size+1, _size+1, 0.0f);
	RlhUtil::Array2D<float> dSediment(_size+1, _size+1, 0.0f);
	
	while (iterations--) {
		// add water, erode terrain (create sediment)
		for (unsigned int i = 0; i <= _size; i++) {
			for (unsigned int j = 0; j <= _size; j++) {
				float w = (water.at(i, j) += kR.at(i, j));
				float sed = kS.at(i, j) * w;
				
				sediment.at(i, j) += sed;
				at(i, j) -= sed;
			}
		}
		
		dWater.fill(0.0f);
		dSediment.fill(0.0f);
		
		// transport water and sediment to neighboring cells
		for (unsigned int i = 0; i <= _size; i++) {
			for (unsigned int j = 0; j <= _size; j++) {
				float w = water.at(i, j);
				float a = at(i, j) + w;
				float m = sediment.at(i, j);
				
				// boundaries
				unsigned int startX = (i == 0) ? 0 : (i-1);
				unsigned int endX = (i == _size) ? _size : (i+1);
				unsigned int startY = (j == 0) ? 0 : (j-1);
				unsigned int endY = (j == _size) ? _size : (j+1);
				
				// count total a, total d
				float aTotal = 0.0f, dTotal = 0.0f;
				float d[9];
				int count = 0;
				
				for (unsigned int x = startX; x <= endX; x++) {
					for (unsigned int y = startY; y <= endY; y++) {
						if (x == i && y == j)
							continue;

						float aXY = at(x, y) + water.at(x, y);
						aTotal += aXY;
						
						float dXY = a - aXY;
						d[count++] = dXY;
						
						if (dXY > 0.0f) {
							dTotal += dXY;
						}
					}
				}
				
				float aAvg = aTotal / count;
				float distr = (w < aAvg) ? w : aAvg;
				count = 0;
				
				for (unsigned int x = startX; x <= endX; x++) {
					for (unsigned int y = startY; y <= endY; y++) {
						if (x == i && y == j)
							continue;
						
						float dXY = d[count++];
						
						if (dXY > 0.0f) {
							float dw = distr * dXY / dTotal;
							float dm = m * dw / w;
							dWater.at(x, y) += dw;
							dSediment.at(x, y) += dm;
						}
					}
				}
			}
		}
		
		// evaporation (also add water and sediment deltas from last step)
		for (unsigned int x = 0; x <= _size; x++) {
			for (unsigned int y = 0; y <= _size; y++) {
				water.at(x, y) += dWater.at(x, y);
				sediment.at(x, y) += dSediment.at(x, y);
				
				float w = (water.at(x, y) *= (1.0f - kE.at(x,y)));
				float mMax = w*kC.at(x, y);
				float dm = sediment.at(x, y) - mMax;
				if (dm > 0.0f) {
					sediment.at(x, y) -= dm;
					at(x, y) += dm;
				}
			}
		}
		
		dWater.fill(0.0f);
		dSediment.fill(0.0f);
	}
}


void HeightMap::addNormalIfPossible(Vec3 &dest, Vec3 *normals, int i, int j) const {
	if (i >= 0 && j >= 0 && i < _size && j < _size) {
		dest += normals[j*_size + i];
	}
}


void HeightMap::computeNormals() const {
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


static const float NOISE_FAC = 0.12f;


static void getInterpolationFactors(float t, float *facs) {
    float t2 = t * t;
    float t3 = t2 * t;
    float tmin = 1.0f - t;
    
    facs[0] = tmin*tmin*tmin / 6.0f;
    facs[1] = (3.0f*t3 - 6.0f*t2 + 4.0f) / 6.0f;
    facs[2] = (3.0f*(-t3 + t2 + t) + 1.0f) / 6.0f;
    facs[3] = t3 / 6.0f;
}


float HeightMap::heightAt(float x, float y, Vec3 *normal) const {
	// normalize x,y
	x /= scaleFactor;
	y /= scaleFactor;
	
	// integer offsets into data
	int ix = (int) x;
	int iy = (int) y;
	
	// if its outside, return dummy values
	if (ix < 0 || iy < 0 || ix > _size || iy > _size) {
		if (normal) *normal = Vec3(0, 0, 1);
		return minHeight();
	}
	
	// relative offsets within one cell
	float tx = x-ix;
	float ty = y-iy;
	
	// interpolate between 16 height values - use bezier-curves.
	// interpolate across x first, then among the interpolated values
	float height = 0.0f, yHeight;
	float facx[4], facy[4];
	
	getInterpolationFactors(tx, facx);
	getInterpolationFactors(ty, facy);
	
	for (int i = 0; i < 4; i++) {
		yHeight = 0.0f;
		for (int j = 0; j < 4; j++)
			yHeight += at(ix+i-1, iy+j-1) * facy[j];
		height += yHeight * facx[i];
	}
	
	// get noise together with the first derivative
	float heightNoise, nx, ny;
	heightNoise = sdnoise2(x, y, &nx, &ny);
	nx *= NOISE_FAC;
	ny *= NOISE_FAC;
	
	// add noise to height
	height += NOISE_FAC * (heightNoise - 0.5f);
		
	if (normal) {
		// interpolate between 4 normal values
		float tx2 = 1.0 - tx;
		float ty2 = 1.0 - ty;
		Vec3 interpolated = (tx2 * ty2 * normalAt(ix, iy)
			               + tx  * ty2 * normalAt(ix+1, iy)
			               + tx  * ty  * normalAt(ix+1, iy+1)
			               + tx2 * ty  * normalAt(ix, iy+1));
	
		// make normal have z==1
		interpolated *= 1.0f / interpolated.z;
	
		*normal = Vec3(interpolated.x - nx, interpolated.y - ny, 1.0f);
		normal->normalize();
	}
	
	return height;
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
	RlhUtil::Random random(seed);
	int	i, j;
	int	stride;
	int	oddline;
	int subSize;
	float ratio, scale;

	if (!MathUtil::isPowerOf2(size) || (size==1)) {
		return NULL;
	}
	
	HeightMap *result = new HeightMap(size, size);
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

HeightMap *HeightMap::fromNoise(int size, unsigned int seed) {
	if (!MathUtil::isPowerOf2(size) || (size==1)) {
		return NULL;
	}
	
	HeightMap *result = new HeightMap(size, size);
	float *data = result->data;
	
	//
	// PARAMETERS
	//
	float mountainRegionPeriod = 1.5;		// roundabout, bigger: smaller periods
	float mountainRegionThreshold = 0.5;	// what is a mountain region? bigger: less, smaller regions
	float relMountainPeriod = 12.0;			// relative to mountain region period
	float baseHeight = 0.03*size;			// base level within land-mass
	float hillHeight = 0.01*size;			// height of hills
	float mountainHeight = 0.06*size;
	
	//
	// RANDOMIZED PARAMETERS
	//
	int islandBumps = 2 + ((unsigned int) seed % 4);
	
	//
	// DERIVED PARAMETERS
	//
	float mtPeriod = mountainRegionPeriod * relMountainPeriod;
	float hillPeriod = mountainRegionPeriod * 6.0;
	
	for (int i = 0; i <= size; i++) {
		for (int j = 0; j <= size; j++) {
			float x = (float) (size - 2*i) / (float) size;
			float y = (float) (size - 2*j) / (float) size;
			float value = 0.0f;
			
			// radius of the main island at this angle - needs TODO
			float angle = atan2(x, y);
			float radius = sqrt(x*x + y*y);
			float islandRadius = 0.8 + 0.2 * sin(angle * islandBumps + cos((islandBumps+3)*angle));
			
			// calc how far inside the land this point is
			float landness = 0.5 - 1.2*MathUtil::smoothstep(radius / islandRadius);
			landness += 0.5*getNoise(x, y, 5.0, seed, 1234.0, true);
			// normalize smoothly to [-1,1]
			landness = MathUtil::smoothstep(landness, -0.5f, 0.5f);
			landness = 2.0*landness - 1.0;
			
			// derive base height from this, and from radius
			value = baseHeight * landness;
			if (landness > 0.0f)
				value *= exp(-radius*radius*10);
			
			// if we are on the land, or at least very close to the shore,
			// we may add some mountains
			if (landness > -0.25) {
				// this means that there CAN be a mountain-range
				float potentialForMts = MathUtil::smoothstep(
						getNoise(x, y, mountainRegionPeriod, seed, 0.0, true), 
						mountainRegionThreshold, 1.0f);
			
				// how the actual mountain looks like:
				float relMountain = getNoise(x, y, mtPeriod, seed, 5.0, true);
				float actualMountain = 0.3 + 0.7*sqrt(relMountain);

				// spikes - especially spike the high mountain regions and centers of regions
				float spikes = 0.2*getNoise(x, y, mtPeriod*3.0, seed)
							 + 0.1*getNoise(x, y, mtPeriod*5.0, seed);
			
				// final mountain elevation
				float mountains = potentialForMts * (potentialForMts * spikes + actualMountain);
			
				// add mountains
				value += landness * mountainHeight * mountains;
				
				// if we have few or no mountains, we should add some hills at least
				float hilliness = 0.4 + 0.6*getNoise(x+5, y, mountainRegionPeriod, seed, 3.141592, true);
				float hillFactor = hilliness * landness * hillHeight * (1.0f-potentialForMts);
				
				// add hills
				value += hillFactor * getNoise(x+5, y+5, hillPeriod, seed, 0, true);
			}
			
			data[i + j*(size+1)] = value;
		}
	}
	
	result->applyModifier(modNothing, 0);
	
	return result;
}


};
