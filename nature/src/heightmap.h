#ifndef __HEIGHTMAP_H__
#define __HEIGHTMAP_H__


class HeightMap {
public:
	int getWidth() { return width; };
	int getHeight() { return height; };
	float &at(int x, int y) { return data[y*width+x]; };
	
	static HeightMap *diamondSquare(int size, unsigned int seed, float heightScale, float h);
	
	void addElevation(float x1, float y1, float x2, float y2, float r, float max);
	void scale(float low, float high);
	
	bool coordValid(int x, int y);
	
private:
	int width;
	int height;
	float *data;
};

#endif /* __HEIGHTMAP_H__ */

