#ifndef __TERRAIN_LIB_BIOME_H__
#define __TERRAIN_LIB_BIOME_H__


#include "RlhUtil/vec3.h"
#include "RlhUtil/sdnoise1234.h"
#include "RlhUtil/bitmap.h"
#include "RlhUtil/texture.h"
#include "TerrainLib/HeightMap.h"
#include "TerrainLib/SurfaceClassifier.h"

#include <vector>


namespace Terrain {


class Biome {

	public:
		Biome(int num);
		
		// Methods to guess something
		virtual float getBiomeProbability(
			float height, float temperature, float humidity
		) const = 0;
		
		virtual SurfaceIntensities getSurfaceIntensities(
			float x, float y, float height, const RlhUtil::Vec3 &normal
		) const = 0;
		
		// Surface Textures used for rendering
		virtual const RlhUtil::Texture *getSurfaceTexture(int surface) const = 0;
		
		inline int number() const { return _number; };
	
	protected:
		static float normedFractalNoise(int levels, float persistence, float x, float y, float factor);
	
	private:
		int _number;
};


class BiomeSurfaceClassifier : public SurfaceClassifier {
	public:
		BiomeSurfaceClassifier(const HeightMap *hm);
		~BiomeSurfaceClassifier();
		
		void addBiome(const Biome *biome);
		
		void setHumidityMap(const RlhUtil::Bitmap *humidity);
		void setTemperatureMap(const RlhUtil::Bitmap *temperature);
		
		virtual SurfaceIntensities getIntensities(
			float x, float y, const float *h, const RlhUtil::Vec3 *normal
		) const;
		
		RlhUtil::Bitmap* createBiomesIntensityBitmap(int size) const;
	
	private:
		const HeightMap *_heightMap;
		std::vector<const Biome*> _biomes;
		
		const RlhUtil::Bitmap *_humidity;
		const RlhUtil::Bitmap *_temperature;
};


}


#endif /* __TERRAIN_LIB_BIOME_H__ */

