#include "Biome.h"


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
	if (sdnoise3(20.0*x, 20.0*y, 0, 0, 0, 0) > 0.5) return 2;
	
	// planted
	return 3;
}
		

		
//		struct Intensities {
//			float surface[SURFACE_COUNT];
//		};

//		const HeightMap *_heightMap;
//		std::vector<const Biome*> _biomes;
//		const RlhUtil::Bitmap *_humidity;
//		const RlhUtil::Bitmap *_temperature;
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

SurfaceClassifier::Intensities BiomeSurfaceClassifier::getIntensities(float x, float y) const
{
	float relX = 0.5f + 0.5f*(x / _heightMap->size());
	float relY = 0.5f + 0.5f*(y / _heightMap->size());
	
	// get temperature, humidity
	float temp = (_temperature != NULL) ? _temperature->floatValueAtRelative(relX, relY) : 0.0f;
	float humid = (_humidity != NULL) ? _humidity->floatValueAtRelative(relX, relY) : 0.0f;
	
	// get height, normal
	RlhUtil::Vec3 normal(0,0,1);
	float height = _heightMap->heightAt(x, y, &normal);
	
	// weigh for every biome
	Intensities result;
	float total = 0.0f;
	for (int bn = 0; bn < _biomes.size(); bn++) {
		float biomeProb = _biomes[bn]->getBiomeProbability(height, temp, humid);

		for (int i = 0; i < SURFACE_COUNT; i++) {
			float val = biomeProb * _biomes[bn]->getSurfaceType(x, y, height, normal);
			result.values[i] += val;
			total += val;
		}
	}
	
	// normalize
	for (int i = 0; i < SURFACE_COUNT; i++)
		result.values[i] /= total;
	
	return result;
}


} //namespace
