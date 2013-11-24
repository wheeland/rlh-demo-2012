#ifndef __TERRAIN_LIB_HEIGHTMAP_H__
#define __TERRAIN_LIB_HEIGHTMAP_H__


#include "RlhUtil/vec3.h"


namespace Terrain {


/**
 * Abstract interface class
 */
class HeightMap
{
	public:
		virtual float heightAt(float x, float y, RlhUtil::Vec3 *normal = 0) const = 0;
		
		virtual float minHeight() const = 0;
		virtual float maxHeight() const = 0;
		virtual float size() const = 0;
		
		virtual bool computesNormalEfficiently() const = 0;
};


}

#endif /* __TERRAIN_LIB_HEIGHTMAP_H__ */

