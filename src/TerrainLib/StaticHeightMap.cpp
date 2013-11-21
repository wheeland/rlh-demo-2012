#include "StaticHeightMap.h"

#include "RlhUtil/mathutil.h"
#include "RlhUtil/random.h"
#include "RlhUtil/array2d.h"
#include "RlhUtil/sdnoise1234.h"

#include <cmath>
#include <cfloat>
#include <cstdio>



using RlhUtil::Array2D;
using RlhUtil::Vec3;


namespace Terrain {


// size must be power of 2
StaticHeightMap::StaticHeightMap(int size) 
	: _size(size)
	, _data(size+1, size+1)
	, _normals(size+1, size+1)
	, _normalsComputed(false)
{
	_lowest = 0.0f;
	_highest = 0.0f;
	
	if (!MathUtil::isPowerOf2(size)) {
		fprintf(stderr, "try to create StaticHeightMap(%d): not a power of 2!\n", size);
	}
}


StaticHeightMap::~StaticHeightMap() {
}


void StaticHeightMap::applyModifier(HeightModifier modifier, void *params) {
	float newMin = FLT_MAX;
	float newMax = -FLT_MAX;
	
	for (int i = 0; i <= _size; i++) {
		for (int j = 0; j <= _size; j++) {
			float &height = _data.at(i, j);
			modifier(height, i, j, params);
			
			if (height < newMin)
				newMin = height;
			if (height > newMax)
				newMax = height;
		}
	}
	
	_lowest = newMin;
	_highest = newMax;
	computeNormals();
}


struct FlattenParams {
	float x;
	float y;
	float radius1;
	float radius2;
};


void StaticHeightMap::modFlatten(float &height, int x, int y, void *params) {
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

void StaticHeightMap::modScale(float &height, int x, int y, void *params) {
	ScaleParams *sParams = (ScaleParams*) params;
	height = sParams->newLow + sParams->factor * (height - sParams->oldLow);
}


void StaticHeightMap::flatten(float x, float y, float r1, float r2) {
	FlattenParams params;
	params.x = x;
	params.y = y;
	params.radius1 = r1;
	params.radius2 = r2;
	
	applyModifier(modFlatten, &params);
}


void StaticHeightMap::scale(float low, float high) {
	ScaleParams params;
	params.oldLow = _lowest;
	params.newLow = low;
	params.factor = (high-low) / (_highest-_lowest);

	applyModifier(modScale, &params);
}


void StaticHeightMap::erode(const ErosionParameters &params, unsigned int iterations) {
	RlhUtil::Array2D<float> kR(_size+1, _size+1);
	RlhUtil::Array2D<float> kS(_size+1, _size+1);
	RlhUtil::Array2D<float> kE(_size+1, _size+1);
	RlhUtil::Array2D<float> kC(_size+1, _size+1);
	
	// fill 2D arrays with given values
	for (unsigned int i = 0; i <= _size; i++) {
		for (unsigned int j = 0; j <= _size; j++) {
			kR.at(i,j) = params.getRain(i, j);
			kR.at(i,j) = params.getSolubility(i, j);
			kE.at(i,j) = params.getEvaporation(i, j);
			kC.at(i,j) = params.getSedimentCapacity(i, j);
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
				_data.at(i, j) -= sed;
			}
		}
		
		dWater.fill(0.0f);
		dSediment.fill(0.0f);
		
		// transport water and sediment to neighboring cells
		for (unsigned int i = 0; i <= _size; i++) {
			for (unsigned int j = 0; j <= _size; j++) {
				float w = water.at(i, j);
				float a = _data.at(i, j) + w;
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

						float aXY = _data.at(x, y) + water.at(x, y);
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
					_data.at(x, y) += dm;
				}
			}
		}
		
		dWater.fill(0.0f);
		dSediment.fill(0.0f);
	}
}


void StaticHeightMap::computeNormals() const {
	RlhUtil::Array2D<RlhUtil::Vec3> avgSquareNormals;
	
	for (int i = 0; i < _size; i++) {
		for (int j = 0; j < _size; j++) {
			float h00 = _data(i,j);
			float h01 = _data(i,j+1);
			float h10 = _data(i+1,j);
			float h11 = _data(i+1,j+1);
			RlhUtil::Vec3 right(1, 0, h10-h00);
			RlhUtil::Vec3 up(0, 1, h01-h00);
			RlhUtil::Vec3 normal1 = right ^ up;
			
			RlhUtil::Vec3 left(-1, 0, h01-h11);
			RlhUtil::Vec3 down(0, -1, h10-h11);
			RlhUtil::Vec3 normal2 = left ^ down;
			
			avgSquareNormals(i, j) = (normal1 + normal2);
			avgSquareNormals(i, j).normalize();
		}
	}
	
	RlhUtil::Array2D<RlhUtil::Vec3> newNormals;
	for (int i = 0; i <= _size; i++) {
		for (int j = 0; j <= _size; j++) {
			Vec3 normal(0, 0, 0);
			
			for (int k = 0; k < 4; k++) {
				int x = i - (k%2);
				int y = j - (k/2);
				if (x >= 0 && y >= 0 && x < _size && y < _size)
					normal += avgSquareNormals(x, y);
			}
			
			normal.normalize();
			newNormals(i, j) = normal;
		}
	}
	
	_normals = newNormals;
	_normalsComputed = true;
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


float StaticHeightMap::heightAt(float x, float y, RlhUtil::Vec3 *normal) const {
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
			yHeight += _data.at(ix+i-1, iy+j-1) * facy[j];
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
		Vec3 interpolated = (tx2 * ty2 * _normals.at(ix, iy)
			               + tx  * ty2 * _normals.at(ix+1, iy)
			               + tx  * ty  * _normals.at(ix+1, iy+1)
			               + tx2 * ty  * _normals.at(ix, iy+1));
	
		// make normal have z==1
		interpolated *= 1.0f / interpolated.z;
	
		*normal = Vec3(interpolated.x - nx, interpolated.y - ny, 1.0f);
		normal->normalize();
	}
	
	return height;
}



static float avgDiamondVals (int i, int j, int stride, int size, int _size, float *fa) {
	if (i == 0)
	return (float) ((fa[(i*size) + j-stride] +
			 fa[(i*size) + j+stride] +
			 fa[((_size-stride)*size) + j] +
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
			 fa[(i*size) + _size-stride]) * .25f);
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


void StaticHeightMap::makeDiamondSquare(unsigned int seed, float heightScale, float h) {
	RlhUtil::Random random(seed);
	int	i, j;
	int	stride;
	int	oddline;
	float ratio, scale;
	float *fa = _data.data();
	int sizep1 = size()+1;

	ratio = (float) pow (2.f,(float)-h);
	scale = heightScale * ratio;

	stride = _size / 2;
	fa[0] =
	  fa[(_size*sizep1)+0] =
		fa[(_size*sizep1)+_size] =
		  fa[(0*sizep1)+_size] = 0.f;
	
	while (stride) {
		for (i=stride; i<_size; i+=stride) {
			for (j=stride; j<_size; j+=stride) {
				fa[(i * sizep1) + j] = scale * random.getFloat(-0.5f, 0.5f) +
					avgSquareVals (i, j, stride, sizep1, fa);
				j += stride;
			}
			i += stride;
		}

		oddline = 0;
		for (i=0; i<_size; i+=stride) {
			oddline = (oddline == 0);
			for (j=0; j<_size; j+=stride) {
				if ((oddline) && !j) j+=stride;

				fa[(i * sizep1) + j] =
					scale * random.getFloat(-0.5f, 0.5f) +
					avgDiamondVals (i, j, stride, sizep1, _size, fa);

				if (i==0)
					fa[(_size*sizep1) + j] = fa[(i * sizep1) + j];
				if (j==0)
					fa[(i*sizep1) + _size] = fa[(i * sizep1) + j];

				j+=stride;
			}
		}

		scale *= ratio;
		stride >>= 1;
	}
	
	applyModifier(modNothing, 0);
}


};
