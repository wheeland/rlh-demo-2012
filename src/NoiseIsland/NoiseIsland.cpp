#include "NoiseIsland.h"
#include "RlhUtil/mathutil.h"
#include "RlhUtil/sdnoise1234.h"

#include <cmath>
#include <cfloat>


static float getNoise(float x, float y, float factor, int seed, float ofs = 0.0f, bool normed = false) {
	float result = sdnoise3(ofs + x * factor, ofs + y * factor, seed, 0, 0, 0);
	return normed ? (0.5f + 0.5f * result) : result;
}


NoiseIsland::NoiseIsland(float r, int s, float mh, float wd)
{
	radius = r;
	seed = s;
	waterDepth = (wd > 0) ? wd : (-wd);
	maximumHeight = mh;
	
	// PARAMETERS
	mountainRegionPeriod = 1.5;			// roundabout, bigger: smaller periods
	mountainRegionThreshold = 0.5;		// what is a mountain region? bigger: less, smaller regions
	relMountainPeriod = 12.0;			// relative to mountain region period
	hillRegionPeriod = 10.0;
	relHillPeriod = 4.0;
	
	baseHeight = 0.15*mh;				// base level within land-mass
	hillHeight = 0.04*mh;				// height of hills
	mountainHeight = 0.75*mh;
	
	// RANDOMIZED PARAMETERS
	islandBumps = 2 + ((unsigned int) seed % 4);
	
	// DERIVED PARAMETERS
	mtPeriod = mountainRegionPeriod * relMountainPeriod;
	hillPeriod = hillRegionPeriod * relHillPeriod;
}

float NoiseIsland::heightAt(float x, float y, RlhUtil::Vec3 *normal) const
{
	float value = 0.0f;
	x /= radius;
	y /= radius;
	
	// radius of the main island at this angle - needs TODO
	float angle = atan2(x, y);
	float relDist = sqrt(x*x + y*y);
	float islandRadius = 0.8 + 0.2 * sin(angle * islandBumps + cos((islandBumps+3)*angle));
	
	// calc how far inside the land this point is
	float landness = 0.5 - 1.2*MathUtil::smoothstep(relDist / islandRadius);
	landness += 0.5*getNoise(x, y, 5.0, seed, 1234.0, true);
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
		float potentialForMts = MathUtil::smoothstep(
				getNoise(x, y, mountainRegionPeriod, seed, 0.0, true), 
				mountainRegionThreshold, 1.0f);
	
		// how the actual mountain looks like:
		float relMountain = getNoise(x, y, mtPeriod, seed, 5.0, true);
		float actualMountain = 0.3 + 0.7*sqrt(relMountain);

		// spikes - especially spike the high mountain regions and centers of regions
		float spikes = 0.2*getNoise(x, y, mtPeriod*3.0, seed)
					 + 0.1*getNoise(x, y, mtPeriod*5.0, seed);
	
		// final mountain elevation
		float mountains = potentialForMts * (potentialForMts * spikes + actualMountain);
	
		// add mountains
		value += elevationFactor * mountainHeight * mountains;
		
		// if we have few or no mountains, we should add some hills at least
		float hilliness = 0.2 + 0.8*getNoise(x+5, y, hillRegionPeriod, seed, 3.141592, true);
		float hillFactor = pow(hilliness, 2.0) * hillHeight * (1.0f-potentialForMts);
		
		// add hills - different sizes
		float hills = getNoise(x+5, y+5, hillPeriod, seed, 0, true);
		hills += 0.5*getNoise(x+20, y+30, hillPeriod*1.5, seed, 0, true);
		value += elevationFactor * hillFactor * hills;
	}
	
	// if we are in the water, scale smoothly down to the given depth
	if (value < 0.0) {
		float waterness = MathUtil::smoothstep(-landness);
		value *= (0.1 + 0.9*waterness) * waterDepth;
	}
	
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

