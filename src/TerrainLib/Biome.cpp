#include "Biome.h"
#include "RlhUtil/mathutil.h"
#include <cstdio>
	

static float getFractalNoise(int levels, float persistence, float x, float y, float factor, float seed, float ofs = 0.0f, bool normed = false) {
	float result = 0.0f;
	float amp = 1.0f;
	float freq = factor;
	float total = 0.0f;
	for (int i = 0; i < levels; i++) {
		result += amp * sdnoise3(ofs + x*freq, ofs + y*freq, seed, 0, 0, 0);
		total += amp;
		amp *= persistence;
		freq *= 2.0f;
	}
	return normed ? (0.5f + 0.5f*result/total) : result;
}



namespace Terrain {


Biome::Biome(int num, float h1, float h2)
{
	_h1 = h1;
	_h2 = h2;
	_hRange = (h2 - h1) / 5.0f;
}

float Biome::getBiomeProbability(float height, float temperature, float humidity) const
{
	if (height < _h2)
		return 0.1 + 0.9*MathUtil::smoothstep(height, _h1 - _hRange, _h1);
	return 0.1 + 0.9*MathUtil::smoothstep(height, _h2 + _hRange, _h2);
}

SurfaceIntensities Biome::getSurfaceIntensities(float x, float y, float height, const RlhUtil::Vec3 &normal) const
{
	SurfaceIntensities result;
	float water = MathUtil::smoothstep(height, 3.5f, 0.5f);
	float rock =  (1-water) * MathUtil::smoothstep(normal.z, 0.9f, 0.7f);
	
	float noise = getFractalNoise(3, 0.7, x, y, 15, 0, 0, true);
	float plain = (1-rock-water) * MathUtil::smoothstep(noise, 0.45f, 0.48f);
	float planted = 1-rock-water-plain;
	
	// rock?
	result.values[0] = water;
	result.values[1] = rock;
	result.values[2] = plain;
	result.values[3] = planted;
	
	return result;
}


BiomeSurfaceClassifier::BiomeSurfaceClassifier(const HeightMap *hm)
{
	_heightMap = hm;
	_humidity = NULL;
	_temperature = NULL;
}


BiomeSurfaceClassifier::~BiomeSurfaceClassifier()
{
}


void BiomeSurfaceClassifier::addBiome(const Biome *biome)
{
	_biomes.push_back(biome);
}


void BiomeSurfaceClassifier::setHumidityMap(const RlhUtil::Bitmap *humidity)
{
	_humidity = humidity;
}

void BiomeSurfaceClassifier::setTemperatureMap(const RlhUtil::Bitmap *temperature)
{
	_temperature = temperature;
}

SurfaceIntensities BiomeSurfaceClassifier::getIntensities(
	float x, float y, const float *h, const RlhUtil::Vec3 *n
) const
{
	float relX = 0.5f + 0.5f*(x / _heightMap->size());
	float relY = 0.5f + 0.5f*(y / _heightMap->size());
	
	// get temperature, humidity
	float temp = (_temperature != NULL) ? _temperature->floatValueAtRelative(relX, relY) : 0.0f;
	float humid = (_humidity != NULL) ? _humidity->floatValueAtRelative(relX, relY) : 0.0f;
	
	// get height, normal
	float height;
	RlhUtil::Vec3 normal(0,0,1);
	if (h && n) {
		height = *h;
		normal = *n;
	} else {
		height = _heightMap->heightAt(x, y, &normal);
	}
	
	// weigh for every biome
	SurfaceIntensities result;
	for (int bn = 0; bn < _biomes.size(); bn++) {
		float biomeProb = _biomes[bn]->getBiomeProbability(height, temp, humid);

		result.add(_biomes[bn]->getSurfaceIntensities(relX, relY, height, normal), biomeProb);
	}
	result.normalize();
	
	return result;
}

RlhUtil::Bitmap* BiomeSurfaceClassifier::createBiomesIntensityBitmap(int size) const
{
	RlhUtil::Bitmap *bm = new RlhUtil::Bitmap(size, size, _biomes.size());
	float tSize = _heightMap->size();

	for (int i = 0; i < bm->width(); i++) {
		for (int j = 0; j < bm->height(); j++) {
			float relx = (float) i / (float) (bm->width() - 1);
			float rely = (float) j / (float) (bm->height() - 1);
			
			// get height, normal
			float height = _heightMap->heightAt((2*relx-1) * tSize, (2*rely-1) * tSize, 0);
	
			// get temperature, humidity
			float temp = (_temperature != NULL) ? _temperature->floatValueAtRelative(relx, rely) : 0.0f;
			float humid = (_humidity != NULL) ? _humidity->floatValueAtRelative(relx, rely) : 0.0f;
			
			for (int k = 0; k < _biomes.size(); k++) {
				bm->at(i, j, k) = 255 * _biomes[k]->getBiomeProbability(height, temp, humid);
			}
		}
	}
	
	return bm;
}


} //namespace
