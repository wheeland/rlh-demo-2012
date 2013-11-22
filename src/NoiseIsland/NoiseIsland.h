#ifndef __TERRAIN_LIB_NOISE_ISLAND_H__
#define __TERRAIN_LIB_NOISE_ISLAND_H__

#include "TerrainLib/HeightMap.h"


/**
 * Completely noise-based island generation
 */
class NoiseIsland : public Terrain::HeightMap
{
	public:
		NoiseIsland(float radius, float seed, float maxHeight, float waterDepth);
		
		virtual float heightAt(float x, float y, RlhUtil::Vec3 *normal) const;
		
		virtual float minHeight() const;
		virtual float maxHeight() const;
		virtual float size() const;
	
	private:
		// island shape
		float radius;
		int islandBumps;
		float seed;
		
		// heights
		float waterDepth;
		float maximumHeight;
};


#endif /* __TERRAIN_LIB_NOISE_ISLAND_H__ */

