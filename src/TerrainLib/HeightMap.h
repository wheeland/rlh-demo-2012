#ifndef __TERRAIN_LIB_HEIGHTMAP_H__
#define __TERRAIN_LIB_HEIGHTMAP_H__

namespace TerrainLib {


/**
 * Abstract interface class
 */
class HeightMap
{
	public:
		float heightAt(float x, float y) = 0;
		float heightAndNormalAt(float x, float y, float &nx, float &ny, float &nz) = 0;
		
		float minHeight() = 0;
		float maxHeight() = 0;
}


}

#endif /* __TERRAIN_LIB_HEIGHTMAP_H__ */

