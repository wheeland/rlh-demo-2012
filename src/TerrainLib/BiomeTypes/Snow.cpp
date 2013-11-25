#include "TerrainLib/BiomeTypes/Snow.h"
#include "RlhUtil/mathutil.h"


namespace Terrain {
namespace BiomeTypes {

Snow::Snow(int num)
	: Biome(num)
{
}

float Snow::getBiomeProbability(
	float height, float temperature, float humidity
) const
{
	return MathUtil::smoothstep<float>(height, 2000.0, 2400.0);
}

SurfaceIntensities Snow::getSurfaceIntensities(
	float x, float y, float height, const RlhUtil::Vec3 &normal
) const
{
	float water = MathUtil::smoothstep(height, 2.0f, 0.0f);
	float rock = (1-water) * MathUtil::smoothstep(normal.z, 0.9f, 0.8f);
	float planted = (1-water-rock) * 0.5f;
	float plain = (1-water-rock) * 0.5f;
	
	SurfaceIntensities result;
	result.values[0] = water;
	result.values[1] = rock;
	result.values[2] = plain;
	result.values[3] = planted;
	
	return result;
}
		
const RlhUtil::Texture *Snow::getSurfaceTexture(int surface) const
{
	if (surface == 1)
		return RlhUtil::TextureManager::instance()->loadTexture("data/textures/rock2.jpg");
	return RlhUtil::TextureManager::instance()->loadTexture("data/textures/snow.jpg");
}

}
}

