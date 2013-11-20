#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


#include "vec3.h"


namespace Terrain {


class HeightMap {
	private:
		void computeNormals() const;
		void addNormalIfPossible(Vec3 &dest, Vec3 *normals, int i, int j) const;
	
		// modifies the height of a single grid position, based on certain parameters
		typedef void (*HeightModifier)(float&,int,int,void*);
		void applyModifier(HeightModifier modifier, void *params);
	
		static void modNothing(float &height, int x, int y, void *params) {};
		static void modFlatten(float &height, int x, int y, void *params);
		static void modScale(float &height, int x, int y, void *params);
		
		// private accessors
		float at(int x, int y) const;
		float& at(int x, int y);
		const Vec3& normalAt(int x, int y) const;
	
		int _size;
		float *data;
		
		mutable Vec3 *normals;
		mutable bool normalsComputed;
	
		// min/max height
		float lowest;
		float highest;
		
		float scaleFactor;

	public:
		// size must be power of 2
		HeightMap(int resolution, float totalSize);
		~HeightMap();
		
		void setTotalSize(float s) { scaleFactor = s / _size; };
		
		// sizes / height ranges
		inline float totalSize() const { return _size*scaleFactor; };
		inline int resolution() const { return _size; };
		inline float maxHeight() const { return highest; };
		inline float minHeight() const { return lowest; };
		inline float heightRange() const { return highest-lowest; };
		inline float relHeight(float t) const { return lowest + t*(highest-lowest); };
	
		// accessors for heights and normals
		float heightAt(float x, float y, Vec3 *normal = 0) const;
		
		// ruggedness from 0..1
		float ruggedAt(float x, float y) const;
		
		static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
		static HeightMap *fromNoise(int size, float phases, float seed, float maxHeight = 1.0);
	
		void flatten(float x, float y, float r1, float r2);
		void scale(float low, float high);
		void blur(int radius);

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


};

#endif /* __HEIGHTMAP_H__ */

