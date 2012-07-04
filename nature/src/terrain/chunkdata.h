#ifndef __CHUNKDATA_H__
#define __CHUNKDATA_H__


class ChunkData;


#include <terrain/heightmap.h>
#include <noise.h>
#include <vec3.h>

#include <containers/simplelist.h>



class ChunkData {
public:
	static const int CHUNK_SIZE = 16;
	
	int x;
	int y;
	int level;
	int lastUsed;
	
	SimpleList<float> vertices;
	SimpleList<float> normals;
	SimpleList<unsigned short> wireframeIndices;
	SimpleList<unsigned short> terrainIndices;
	SimpleList<unsigned short> ribbonIndices;
	
	ChunkData(HeightMap *map, int x, int y, int level, float scale = 1.0f);
	~ChunkData() {};
	
	static bool prevUsed(const ChunkData *d1, const ChunkData *d2);
	static int bytesPerChunk();
	
private:
	void addToVector(SimpleList<float> &vec, float x, float y, float z);
	static Vec3 getVertToVertNormal(HeightMap *map, int x1, int y1, int x2, int y2);
};


#endif /* __CHUNKDATA_H__ */

