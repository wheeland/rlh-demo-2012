#ifndef __TERRAIN_LIB_STATIC_HEIGHT_MAP_H__
#define __TERRAIN_LIB_STATIC_HEIGHT_MAP_H__


#include "TerrainLib/HeightMap.h"
#include "RlhUtil/array2d.h"


namespace Terrain {


/**
 * Height map that stores data in grid
 */
class StaticHeightMap : public HeightMap
{
	private:
		void computeNormals() const;
	
		// modifies the height of a single grid position, based on certain parameters
		typedef void (*HeightModifier)(float&,int,int,void*);
		void applyModifier(HeightModifier modifier, void *params);
	
		static void modNothing(float &height, int x, int y, void *params) {};
		static void modFlatten(float &height, int x, int y, void *params);
		static void modScale(float &height, int x, int y, void *params);
		
		// Members
		int _size;
		RlhUtil::Array2D<float> _data;
		
		mutable RlhUtil::Array2D<RlhUtil::Vec3> _normals;
		mutable bool _normalsComputed;
	
		// min/max height
		float _lowest;
		float _highest;

	public:
		// size must be power of 2 - generate from diamond square
		StaticHeightMap(int size);
		~StaticHeightMap();
		
		// Generators
		void makeDiamondSquare(unsigned int seed, float heightScale, float h);
		
		void flatten(float x, float y, float r1, float r2);
		void scale(float low, float high);
	
		// accessors for heights and normals
		virtual float maxHeight() const { return _highest; };
		virtual float minHeight() const { return _lowest; };
		virtual float size() const { return _size; };
		virtual float heightAt(float x, float y, RlhUtil::Vec3 *normal) const;

		// parameters for hydraulic erosion algorithm may be varying
		// (influenced by temperature, humidity, river springs...)
		struct ErosionParameters {
			virtual float getRain(float x, float y) const = 0;
			virtual float getSolubility(float x, float y) const = 0;
			virtual float getEvaporation(float x, float y) const = 0;
			virtual float getSedimentCapacity(float x, float y) const = 0;
		};
		
		void erode(const ErosionParameters &params, unsigned int iterations);
};


}


#endif /* __TERRAIN_LIB_STATIC_HEIGHT_MAP_H__ */

