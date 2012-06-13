#ifndef __TERRAIN_H__
#define __TERRAIN_H__


class Terrain;
struct TerrainRenderOptions;


#include "heightmap.h"
#include "terrainnode.h"
#include "chunkdata.h"
#include "vec3.h"

#include <map>
#include <GL/gl.h>



struct TerrainRenderOptions {
	Vec3 eyePos;
	bool showWireframe;
	bool showNormals;
	float wireframeThickness;
	float threshold;
	int frame;
};


class Terrain {
public:
	Terrain(HeightMap *hm);
	~Terrain();
	
	ChunkData *getChunkData(int x, int y, int level);
	void releaseChunkData(ChunkData *data);
	
	void render(Vec3 eyePos);
	int getSize() { return size; };
	float heightAt(float x, float y);
	
	bool showWireframe;
	float wireframeThickness;
	float detailThreshold;

protected:
	HeightMap *heightMap;
	TerrainNode *rootNode;
	GLuint texture;
	float scale;
	int size;

private:
	int renderStep;
	
	struct ChunkKey {
		int x;
		int y;
		int level;
		
		bool operator()(const ChunkKey &lhs, const ChunkKey &rhs) const {
			if (lhs.x == rhs.x)
				if (lhs.y == rhs.y)
					return (lhs.level < rhs.level);
				else
					return (lhs.y < rhs.y);
			else
				return (lhs.x < rhs.x);
		}
		
		bool operator==(const ChunkKey &rhs) const {
			return (x == rhs.x) && (y == rhs.y) && (level == rhs.level);
		}
	};
	
	typedef std::map<ChunkKey, ChunkData*, ChunkKey> ChunkMap;
	
	void clearChunks(ChunkMap &map);
	
	ChunkMap activeChunkData;
	ChunkMap cachedChunkData;
};


#endif /* __TERRAIN_H__ */

