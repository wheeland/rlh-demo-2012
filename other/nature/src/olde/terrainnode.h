#ifndef __TERRAINNODE_H__
#define __TERRAINNODE_H__


#include <vector>
#include "vec3.h"


class TerrainNode {
public:
	TerrainNode(unsigned int s, float terrainSize);

	int render(Vec3 &eyePos);
	
	static const int CHUNK_SIZE = 32;

private:
	class TerrainData {
		std::vector<float> heights;
		std::vector<float> vertices;
		std::vector<unsigned short> indices;
	};
	
	TerrainNode(TerrainNode *p, unsigned int s, int which, float h0, float h1, float h2, float h3);
	void generateTerrainData();
	void renderTerrainData();
	void createChildren();
	
	// seed value to feed to PRNG
	// first 32bit float: center offset
	// next four 32bit ints: seeds for children
	unsigned int seed;
	
	TerrainNode *parent;
	int level;
	float x;
	float y;
	float size;
	
	// height values for top left, top right, bottom left, bottom right, center
	float heights[5];
	float getHeightAverage(int first, int second) {
		return (heights[first] + heights[second]) / 2.0f;
	}
	
	// at least one should be non-NULL
	TerrainData *terrainData;
	TerrainNode **children;
};



#endif /* __TERRAINNODE_H__ */

