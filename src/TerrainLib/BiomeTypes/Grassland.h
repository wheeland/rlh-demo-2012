#ifndef __TERRAIN_LIB_BIOME_GRASSLAND_H__
#define __TERRAIN_LIB_BIOME_GRASSLAND_H__

#include "TerrainLib/Biome.h"

namespace Terrain {
namespace BiomeTypes {

class Grassland : public Biome {

	public:
		Grassland(int num);
		
		// Methods to guess something
		virtual float getBiomeProbability(
			float height, float temperature, float humidity
		) const ;
		
		virtual SurfaceIntensities getSurfaceIntensities(
			float x, float y, float height, const RlhUtil::Vec3 &normal
		) const;
		
		// Surface Textures used for rendering
		virtual const RlhUtil::Texture *getSurfaceTexture(int surface) const;
	
	private:
};

}
}

#endif /* __TERRAIN_LIB_BIOME_GRASSLAND_H__ */

