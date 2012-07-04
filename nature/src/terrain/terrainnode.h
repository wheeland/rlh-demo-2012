#ifndef __TERRAINNODE_H__
#define __TERRAINNODE_H__


class TerrainNode;


#include <vector>

#include <vec3.h>
#include <noise.h>
#include <terrain/terrain.h>
#include <terrain/chunkdata.h>


#define TERRAIN_USE_TEXTURES 0


class TerrainNode {
public:
	TerrainNode(Terrain *t);
	~TerrainNode();
	int render(TerrainRenderOptions *options);
	
private:
	TerrainNode(TerrainNode *parent, Noise *noise, int x, int y);
	
	bool chunkDataAvailable();
	void releaseChunkData();
	void releaseChildrenChunkData();
	void renderChunkData(TerrainRenderOptions *options);
	
	void createChildren();
	float getDistance(Vec3 &pos);
	static int getSizeForLevel(int level);
	
	TerrainNode *parent;
	Terrain *terrain;
	int level;
	int x;
	int y;
	
	// either one of those two must be non-null
	ChunkData *chunkData;
	TerrainNode **children;
	
	// does this node or any of its descendants still have ChunkData?
	bool hasChunkData;
};


#endif /* __TERRAINNODE_H__ */

