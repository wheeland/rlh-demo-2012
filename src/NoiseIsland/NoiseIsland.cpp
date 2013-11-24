#include "NoiseIsland.h"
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
	biomes.push_back(new Terrain::Biome(0, 0, mh/2));
	biomes.push_back(new Terrain::Biome(1, mh/2, mh));
	
	for (int i = 0; i < biomes.size(); i++)
		surfaceClassifier.addBiome(biomes[i]);
}

float NoiseIsland::heightAt(float x, float y, RlhUtil::Vec3 *normal) const
{
	// PARAMETERS
	float mountainRegionPeriod = 1.5;				// roundabout, bigger: smaller periods
	float mountainRegionThreshold = 0.5;			// what is a mountain region? bigger: less, smaller regions
	float relMountainPeriod = 12.0;					// relative to mountain region period
	float hillRegionPeriod = 10.0;
	float relHillPeriod = 4.0;
	
	float baseHeight = 0.15*maximumHeight;			// base level within land-mass
	float hillHeight = 0.04*maximumHeight;			// height of hills
	float mountainHeight = 0.75*maximumHeight;
	
	// DERIVED PARAMETERS
	float mtPeriod = mountainRegionPeriod * relMountainPeriod;
	float hillPeriod = hillRegionPeriod * relHillPeriod;
	int islandBumps = 2 + ((unsigned int) (10*seed) % 4);
	
	float value = 0.0f;
	x /= radius;
	y /= radius;
	
	// radius of the main island at this angle - needs TODO
	float angle = atan2(x, y);
	float islandRadius = 0.8 + 0.2 * sin(seed + angle * islandBumps + cos((islandBumps+3*angle)*angle));
	float relDist = sqrt(x*x + y*y) / islandRadius;
	
	// calc how far inside the land this point is
	float landness = 0.5 - 1.2*MathUtil::smoothstep(relDist);
//	landness += 0.5*getNoise(x, y, 5.0, seed, 1234.0, true);
	// normalize smoothly to [-1,1]
	landness = MathUtil::smoothstep(landness, -0.5f, 0.5f);
	landness = 2.0*landness - 1.0;
	
	// derive base height from this, and from radius
	value = landness;
	if (landness > 0.0f)
		value *= baseHeight * exp(-relDist*relDist*10);
	
	// if we are on the land, or at least very close to the shore,
	// we may add some mountains, maybe we will even rise out of the water
	if (landness > -0.25) {
		// from 0.0 to 1.0, growing inwards
		float elevationFactor = sqrt(((landness+0.25) / 1.25));
		
		// this means that there CAN be a mountain-range
		float potentialForMts =pow(MathUtil::smoothstep(
				getNoise(x, y, mountainRegionPeriod, seed, 0.0, true), 
				mountainRegionThreshold, 1.0f), 0.75);
	
		// how the actual mountain looks like:
		float relMountain = getNoise(x, y, mtPeriod, seed, 5.0, true);
		float actualMountain = 0.25 + 0.4*sqrt(relMountain);

		// spikes - especially spike the high mountain regions and centers of regions
		float spikes = 0.3*getFractalNoise(4, 0.5, x, y, mtPeriod*1.5, seed, 12.0, true);
	
		// final mountain elevation
		float mountains = potentialForMts * (sqrt(potentialForMts) * spikes + actualMountain);
	
		// add mountains
		value += elevationFactor * mountainHeight * mountains;
		
		// if we have few or no mountains, we should add some larger heights at least
		float largeHillHeights = 5.0 * hillHeight;
		float largeHillPeriod = 0.3 * hillRegionPeriod;
		value += elevationFactor * (1.0f-potentialForMts) * largeHillHeights *
				getNoise(x+5, y-5, largeHillPeriod, seed, 31.41592, true);
		
		// ..and some much smaller hills, in some hilly regions
		float hilliness = 0.2 + 0.8*getNoise(x+5, y, hillRegionPeriod, seed, 3.141592, true);
		float hillFactor = pow(hilliness, 2.0) * hillHeight * (1.0f-potentialForMts);
		
		// add hills - different sizes
		float hills = 0.5 + getFractalNoise(3, 0.5, x, y, hillPeriod, seed, 123.0, true);
		value += elevationFactor * hillFactor * hills;
	}
	
	// if we are in the water, scale smoothly down to the given depth
	if (value < 0.0) {
		float waterness = MathUtil::smoothstep(-landness);
		waterness *= (relDist - 0.5);
		value *= (0.1 + 0.9*waterness) * waterDepth;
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

