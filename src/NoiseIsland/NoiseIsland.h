#ifndef __TERRAIN_LIB_NOISE_ISLAND_H__
#define __TERRAIN_LIB_NOISE_ISLAND_H__

#include "TerrainLib/HeightMap.h"


/**
 * Completely noise-based island generation
 */
class NoiseIsland : public Terrain::HeightMap
{
	public:
		NoiseIsland(float radius, int seed, float maxHeight, float waterDepth);
		
		virtual float heightAt(float x, float y, RlhUtil::Vec3 *normal) const;
		
		virtual float minHeight() const;
		virtual float maxHeight() const;
		virtual float size() const;
	
	private:
		float radius;
		int seed;
		float waterDepth;
		float maximumHeight;
		
		//
		// PARAMETERS
		//
		float mountainRegionPeriod;			// roundabout, bigger: smaller periods
		float mountainRegionThreshold;		// what is a mountain region? bigger: less, smaller regions
		float relMountainPeriod;			// relative to mountain region period
		float hillRegionPeriod;
		float relHillPeriod;
		
		float baseHeight;					// base level within land-mass
		float hillHeight;					// height of hills
		float mountainHeight;
		
		//
		// RANDOMIZED PARAMETERS
		//
		int islandBumps;
	
		//
		// DERIVED PARAMETERS
		//
		float mtPeriod;
		float hillPeriod;
};


#endif /* __TERRAIN_LIB_NOISE_ISLAND_H__ */

