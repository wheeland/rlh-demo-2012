#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


#include "vec3.h"


class HeightMap {
public:
	~HeightMap();
	
	int getWidth() { return width; };
	int getHeight() { return height; };
	float &at(int x, int y) { return data[y*(width+1)+x]; };
	Vec3 &normalAt(int x, int y) { if (!normals) computeNormals(); return normals[y*(width+1)+x]; };
	void generateShadowMap(unsigned char *out, int size, Vec3 lightPos, Vec3 ambientColor, Vec3 diffuseColor);
	
	static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
	
	void addElevation(float x1, float y1, float x2, float y2, float r, float max);
	void scale(float low, float high);
	
	bool coordValid(int x, int y);
	
private:
	void computeNormals();
	
	int width;
	int height;
	float *data;
	Vec3 *normals;
};

#endif /* __HEIGHTMAP_H__ */

