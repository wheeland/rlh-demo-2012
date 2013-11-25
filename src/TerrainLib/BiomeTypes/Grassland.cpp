#include "TerrainLib/BiomeTypes/Grassland.h"
#include "RlhUtil/mathutil.h"


namespace Terrain {
namespace BiomeTypes {

Grassland::Grassland(int num)
	: Biome(num)
{
}

float Grassland::getBiomeProbability(
	float height, float temperature, float humidity
) const
{
	float humFactor = MathUtil::doublesmoothstep<float>(humidity, 0.1, 0.3, 0.5, 0.6);
	return 0.6f;
}

SurfaceIntensities Grassland::getSurfaceIntensities(
	float x, float y, float height, const RlhUtil::Vec3 &normal
) const
{
	float water = MathUtil::smoothstep(height, 2.0f, 0.0f);
	float rock = (1-water) * MathUtil::smoothstep(normal.z, 0.8f, 0.6f);
	float plantNoise = normedFractalNoise(1, 1, x, y, 90.0f);
	plantNoise *= plantNoise;
	float planted = (1-water-rock) * plantNoise;
	float plain = 1-water-rock-planted;
	
	SurfaceIntensities result;
	result.values[0] = water;
	result.values[1] = rock;
	result.values[2] = plain;
	result.values[3] = planted;
	
	return result;
}
		
const RlhUtil::Texture *Grassland::getSurfaceTexture(int surface) const
{
	if (surface == 1)
		return RlhUtil::TextureManager::instance()->loadTexture("data/textures/rock1.jpg");
	return RlhUtil::TextureManager::instance()->loadTexture("data/textures/grass.jpg");
}

}
}

