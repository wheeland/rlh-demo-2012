#include "TerrainLib/BiomeTypes/Beach.h"
#include "RlhUtil/mathutil.h"


namespace Terrain {
namespace BiomeTypes {

Beach::Beach(int num)
	: Biome(num)
{
}

float Beach::getBiomeProbability(
	float height, float temperature, float humidity
) const
{
	return MathUtil::smoothstep(height, 2.5f, 0.0f);
}

SurfaceIntensities Beach::getSurfaceIntensities(
	float x, float y, float height, const RlhUtil::Vec3 &normal
) const
{
	SurfaceIntensities result;
	result.values[0] = 0.25f;
	result.values[1] = 0.25f;
	result.values[2] = 0.25f;
	result.values[3] = 0.25f;
	return result;
}
		
const RlhUtil::Texture *Beach::getSurfaceTexture(int surface) const
{
	return RlhUtil::TextureManager::instance()->loadTexture("data/textures/sand.jpg");
}

}
}

