#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


#include "vec3.h"


namespace Terrain {


class HeightMap {
	private:
		void computeNormals();
		void addNormalIfPossible(Vec3 &dest, Vec3 *normals, int i, int j);
	
		// modifies the height of a single grid position, based on certain parameters
		typedef void (*HeightModifier)(float&,int,int,void*);
		void applyModifier(HeightModifier modifier, void *params);
	
		static void modNothing(float &height, int x, int y, void *params) {};
		static void modFlatten(float &height, int x, int y, void *params);
		static void modScale(float &height, int x, int y, void *params);
	
		int _size;
		float *data;
		mutable Vec3 *normals;
		mutable bool normalsComputed;
	
		// min/max height
		float lowest;
		float highest;

	public:
		// size must be power of 2
		HeightMap(int size);
		~HeightMap();
		
		inline int size() const { return _size; };
		inline float maxHeight() const { return highest; };
		inline float minHeight() const { return lowest; };
		inline float heightRange() const { return highest-lowest; };
	
		float &at(int x, int y);
		Vec3 normalAt(int x, int y);
		bool coordValid(int x, int y);
	
		static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
		static HeightMap *fromNoise(int size, float phases, float seed, float maxHeight = 1.0);
	
		void flatten(float x, float y, float r1, float r2);
		void scale(float low, float high);
		void blur(int radius);
	
};


};

#endif /* __HEIGHTMAP_H__ */

