#include "Biome.h"
	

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


Biome::Biome(int num)
{
}

float Biome::getBiomeProbability(float height, float temperature, float humidity) const
{
	return 1.0f;
}

int Biome::getSurfaceType(float x, float y, float height, const RlhUtil::Vec3 &normal) const
{
	// water?
	if (height < 2.0) return 0;
	
	// rock?
	if (normal.z < 0.8) return 1;
	
	// plain?
	float noise = getFractalNoise(3, 0.7, x, y, 15, 0, 0, true);
	if (noise > 0.5) return 2;
	
	// planted
	return 3;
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

SurfaceClassifier::Intensities BiomeSurfaceClassifier::getIntensities(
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
	Intensities result;
	float total = 0.0f;
	for (int bn = 0; bn < _biomes.size(); bn++) {
		float biomeProb = _biomes[bn]->getBiomeProbability(height, temp, humid);

		int type = _biomes[bn]->getSurfaceType(relX, relY, height, normal);
		
		result.values[type] += biomeProb;
		total += biomeProb;
	}
	
	// normalize
	for (int i = 0; i < SURFACE_COUNT; i++)
		result.values[i] /= total;
	
	return result;
}


} //namespace
