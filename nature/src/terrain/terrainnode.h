#ifndef __TERRAINNODE_H__
#define __TERRAINNODE_H__


class TerrainNode;


#include <vec3.h>
#include <terrain/terrain.h>
#include <terrain/chunkdata.h>
#include <terrain/surfacechunk.h>



class TerrainNode {
public:
	TerrainNode(Terrain *t, const ChunkKey &chunkKey = ChunkKey(0,0,0));
	~TerrainNode();
	int render(TerrainRenderOptions *options);
	
private:
	bool chunkDataAvailable(bool force = false);
	void releaseChunkData();
	void releaseChildrenChunkData();
	
	void renderChunkData(TerrainRenderOptions *options);
	
	Terrain *terrain;
	ChunkKey key;
	
	// extents of this node
	int xStart;
	int yStart;
	int totalSize;
	
	// either one of those two must be non-null
	ChunkData *chunkData;
	SurfaceChunk *surfaceChunk;
	
	TerrainNode **children;
	
	// does this node or any of its descendants still have ChunkData?
	bool hasChunkData;
};


#endif /* __TERRAINNODE_H__ */

