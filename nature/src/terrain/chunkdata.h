#ifndef __CHUNKDATA_H__
#define __CHUNKDATA_H__


class ChunkData;


#include <global.h>
#include <terrain/heightmap.h>
#include <terrain/chunkmapping.h>
#include <containers/simplelist.h>




class ChunkData : public Chunk {
public:
	ChunkData(HeightMap *map, const ChunkKey &k, int lUsed = 0, float scale = 1.0f);
	virtual ~ChunkData() {};
	
	static const int CHUNK_SIZE = 16;
	
	SimpleList<float> vertices;
	SimpleList<unsigned short> wireframeIndices;
	SimpleList<unsigned short> terrainIndices;
	SimpleList<unsigned short> ribbonIndices;
#ifdef CALC_TERRAIN_NORMALS
	SimpleList<float> normals;
#endif
	
	virtual int memorySize() const;
	
private:
	static void addToVector(SimpleList<float> &vec, float x, float y, float z);
	void addNormalToVector(SimpleList<float> &vec, int x, int y);
};


#endif /* __CHUNKDATA_H__ */

