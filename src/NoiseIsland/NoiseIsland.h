#ifndef __TERRAIN_LIB_NOISE_ISLAND_H__
#define __TERRAIN_LIB_NOISE_ISLAND_H__

#include "TerrainLib/HeightMap.h"
#include "TerrainLib/Biome.h"


/**
 * Completely noise-based island generation
 */
class NoiseIsland : public Terrain::HeightMap
{
	private:
		// island shape
		float radius;
		float seed;
		
		// heights
		float waterDepth;
		float maximumHeight;
		
		// biomes
		std::vector<Terrain::Biome*> biomes;
		Terrain::BiomeSurfaceClassifier surfaceClassifier;
		
		float getInsideness(float angle, float relRadius) const;
		float getMountains(float x, float y, float &mountiness) const;
	
	
	public:
		NoiseIsland(float radius, float seed, float maxHeight, float waterDepth);
		
		virtual float heightAt(float x, float y, RlhUtil::Vec3 *normal = 0) const;
		virtual float minHeight() const;
		virtual float maxHeight() const;
		virtual float size() const;
		virtual bool computesNormalEfficiently() const { return false; }
		
		const Terrain::SurfaceClassifier* surfClass() const { return &surfaceClassifier; }
		
		std::vector<const Terrain::Biome*> getBiomes() const;
		
		RlhUtil::Bitmap* createBiomesIntensityBitmap(int size) const {
			return surfaceClassifier.createBiomesIntensityBitmap(size);
		}
};


#endif /* __TERRAIN_LIB_NOISE_ISLAND_H__ */

