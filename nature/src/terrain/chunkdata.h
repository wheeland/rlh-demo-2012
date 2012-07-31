#ifndef __CHUNKDATA_H__
#define __CHUNKDATA_H__


class ChunkData;


#include <global.h>
#include <terrain/heightmap.h>
#include <terrain/chunkmapping.h>
#include <containers/simplelist.h>




class ChunkData : public Chunk {
public:
	ChunkData(HeightMap *map, const ChunkKey &k, int totalSize, int lUsed = 0, float scale = 1.0f);
	virtual ~ChunkData() {};
	
	static const int CHUNK_SIZE = 16;
	
	int lastUsed;
	
	SimpleList<float> vertices;
	SimpleList<unsigned short> wireframeIndices;
	SimpleList<unsigned short> terrainIndices;
	SimpleList<unsigned short> ribbonIndices;
	
#ifndef USE_SHADERS
	SimpleList<float> normals;
#endif
	
	static int bytesPerChunk();
	static bool prevUsed(const ChunkData *d1, const ChunkData *d2);
	static int prevUsed_c(const void *d1, const void *d2) {
		return (*((ChunkData**)d1))->lastUsed - (*((ChunkData**)d2))->lastUsed;
	};
	
private:
	void addToVector(SimpleList<float> &vec, float x, float y, float z);
};


#endif /* __CHUNKDATA_H__ */

