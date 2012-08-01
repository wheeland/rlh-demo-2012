#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


#include <vec3.h>


class HeightMap {
public:
	~HeightMap();
	
	inline int getWidth() { return width; };
	inline int getHeight() { return height; };
	float &at(int x, int y) { return data[y*(width+1)+x]; };
	Vec3 &normalAt(int x, int y) { return normals[y*(width+1)+x]; };
	void generateShadowMap(unsigned char *out, int size, Vec3 lightPos, Vec3 ambientColor, Vec3 diffuseColor);
	
	static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
	
//	void addElevation(float x1, float y1, float x2, float y2, float r, float max);
	void flatten(float x, float y, float r1, float r2);
	void scale(float low, float high);
	
	bool coordValid(int x, int y);
	
private:
	void computeNormals();
	void addNormalIfPossible(Vec3 &dest, Vec3 *normals, int i, int j);
	
	// modifies the height of a single grid position, based on certain parameters
	typedef void (*HeightModifier)(float&,int,int,void*);
	void applyModifier(HeightModifier modifier, void *params);
	
	static void modNothing(float &height, int x, int y, void *params) {};
	static void modFlatten(float &height, int x, int y, void *params);
	static void modScale(float &height, int x, int y, void *params);
	
	int width;
	int height;
	float *data;
	Vec3 *normals;
	
	float lowest;
	float highest;

public:
	inline float maxHeight() const { return highest; };
	inline float minHeight() const { return lowest; };
	inline float heightRange() const { return highest-lowest; };
};

#endif /* __HEIGHTMAP_H__ */

