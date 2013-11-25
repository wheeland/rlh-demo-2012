#include "NoiseIsland.h"

#include "TerrainLib/BiomeTypes/Beach.h"
#include "TerrainLib/BiomeTypes/Grassland.h"
#include "TerrainLib/BiomeTypes/Snow.h"

#include "RlhUtil/mathutil.h"
#include "RlhUtil/sdnoise1234.h"

#include <cmath>
#include <cfloat>


static float getNoise(float x, float y, float factor, float seed, float ofs = 0.0f, bool normed = false) {
	float result = sdnoise3(ofs + x * factor, ofs + y * factor, seed, 0, 0, 0);
	return normed ? (0.5f + 0.5f * result) : result;
}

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


NoiseIsland::NoiseIsland(float r, float s, float mh, float wd)
	: radius(r)
	, seed(s)
	, waterDepth((wd > 0) ? wd : (-wd))
	, maximumHeight(mh)
	, surfaceClassifier(this)
{
	biomes.push_back(new Terrain::BiomeTypes::Beach(0));
	biomes.push_back(new Terrain::BiomeTypes::Grassland(1));
	biomes.push_back(new Terrain::BiomeTypes::Snow(2));
	
	for (int i = 0; i < biomes.size(); i++)
		surfaceClassifier.addBiome(biomes[i]);
}


float NoiseIsland::getInsideness(float angle, float relRadius) const
{
	int islandBumps = 2 + ((unsigned int) (10*seed) % 4);
//	float islandRadius = 0.6 + 0.2 * sin(seed + angle * islandBumps + cos((islandBumps+3*angle)*angle));
	float islandRadius = 0.5 + 0.2 * getFractalNoise(4, 0.4, sin(angle), cos(angle), 1.0, seed, true);
	return 2.0f * MathUtil::smoothstep(relRadius, 2*islandRadius, 0.0f) - 1.0f;
}


float NoiseIsland::getMountains(float x, float y, float &mountiness) const
{
	float mountainRegionPeriod = 1.5;		// roundabout, bigger: smaller periods
	float mountainRegionThreshold = 0.5;	// what is a mountain region? bigger: less, smaller regions
	float relMountainPeriod = 12.0;			// relative to mountain region period
	float mtPeriod = mountainRegionPeriod * relMountainPeriod;
	
	// this means that there CAN be a mountain-range
	float potentialForMts =pow(MathUtil::smoothstep(
			getNoise(x, y, mountainRegionPeriod, seed, 0.0, true), 
			mountainRegionThreshold, 1.0f), 0.75);

	// how the actual mountain looks like:
	float relMountain = getNoise(x, y, mtPeriod, seed, 5.0, true);
	float actualMountain = 0.25 + 0.4*sqrt(relMountain);

	// spikes - especially spike the high mountain regions and centers of regions
	float spikes = 0.3*getFractalNoise(4, 0.5, x, y, mtPeriod*1.5, seed, 12.0, true);
	
	mountiness = potentialForMts;

	// final mountain elevation
	return potentialForMts * (sqrt(potentialForMts) * spikes + actualMountain);
}


float NoiseIsland::heightAt(float x, float y, RlhUtil::Vec3 *normal) const
{
	// PARAMETERS
	float hillRegionPeriod = 10.0;
	float relHillPeriod = 4.0;
	
	float baseHeight = 0.10*maximumHeight;			// base level within land-mass
	float hillHeight = 0.04*maximumHeight;			// height of hills
	float mountainHeight = 0.8*maximumHeight;
	
	// DERIVED PARAMETERS
	float hillPeriod = hillRegionPeriod * relHillPeriod;
	
	// radius of the given point
	x /= radius;
	y /= radius;
	float angle = atan2(x, y);
	float relPtRadius = sqrt(x*x + y*y);
	
	// begin calculation
	float value = 0.0f;
	float insideness = getInsideness(angle, relPtRadius);
	
	// derive base height from this, and from radius
	value = insideness * baseHeight;
	
	// if we are on the land, or at least very close to the shore,
	// we may add some mountains, maybe we will even rise out of the water
	if (insideness > -0.25) {
		// from 0.0 to 1.0, growing inwards
		float elevationFactor = MathUtil::smoothstep<float>(sqrt(((insideness+0.25) / 1.25)), 0, 1);
		
		// add mountains
		float mountiness;
		value += elevationFactor * mountainHeight * getMountains(x, y, mountiness);
		
		// if we have few or no mountains, we should add some larger heights at least
		float largeHillHeights = 5.0 * hillHeight;
		float largeHillPeriod = 0.3 * hillRegionPeriod;
		value += elevationFactor * (1.0f-mountiness) * largeHillHeights *
				getNoise(x+5, y-5, largeHillPeriod, seed, 31.41592, true);
		
		// ..and some much smaller hills, in some hilly regions
		float hilliness = 0.2 + 0.8*getNoise(x+5, y, hillRegionPeriod, seed, 3.141592, true);
		float hillFactor = pow(hilliness, 2.0) * hillHeight * (1.0f-mountiness);
		
		// add hills - different sizes
		float hills = 0.5 + getFractalNoise(3, 0.5, x, y, hillPeriod, seed, 123.0, true);
		value += elevationFactor * hillFactor * hills;
	}
	
	// set normal
	if (normal)
		*normal = RlhUtil::Vec3(0, 0, 1);
	
	return value;
}

float NoiseIsland::minHeight() const
{
	return -waterDepth;
}

float NoiseIsland::maxHeight() const
{
	return maximumHeight;
}

float NoiseIsland::size() const
{
	return 2.0f * radius;
}

std::vector<const Terrain::Biome*> NoiseIsland::getBiomes() const
{
	std::vector<const Terrain::Biome*> result;
	for (int i = 0; i < biomes.size(); i++)
		result.push_back(biomes[i]);
	return result;
}

