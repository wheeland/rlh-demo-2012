#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


namespace Terrain {


class HeightMap {
	private:
		// size must be power of 2
		HeightMap(int size);
	
		void computeNormals();
		void addNormalIfPossible(float *dest, float *normals, int i, int j);
	
		// modifies the height of a single grid position, based on certain parameters
		typedef void (*HeightModifier)(float&,int,int,void*);
		void applyModifier(HeightModifier modifier, void *params);
	
		static void modNothing(float &height, int x, int y, void *params) {};
		static void modFlatten(float &height, int x, int y, void *params);
		static void modScale(float &height, int x, int y, void *params);
	
		int _size;
		float *data;
		float *normals;
	
		// min/max height
		float lowest;
		float highest;

	public:
		~HeightMap();
		
		inline int size() const { return _size; };
		inline float maxHeight() const { return highest; };
		inline float minHeight() const { return lowest; };
		inline float heightRange() const { return highest-lowest; };
	
		float &at(int x, int y);
		void getNormalAt(int x, int y, float *into);
		bool coordValid(int x, int y);
	
		static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
	
		void flatten(float x, float y, float r1, float r2);
		void scale(float low, float high);
	
};


};

#endif /* __HEIGHTMAP_H__ */

