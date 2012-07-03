#ifndef __TERRAIN_H__
#define __TERRAIN_H__


class Terrain;
struct TerrainRenderOptions;


#include <terrain/heightmap.h>
#include <terrain/terrainnode.h>
#include <terrain/chunkdata.h>
#include <vec3.h>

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
	void cleanupCachedChunks();
	
	void setWireframeMode(bool enabled, float thickness = 1.0f);
	
	void render(Vec3 eyePos);
	int getSize() { return size; };
	float heightAt(float x, float y);
	
	float detailThreshold;

protected:
	HeightMap *heightMap;
	TerrainNode *rootNode;
	GLuint texture;
	float scale;
	int size;

private:
	// render options
	int renderStep;
	bool showWireframe;
	float wireframeThickness;
	
	// chunks are organized in a map, indexed by these keys:
	struct ChunkKey {
		ChunkKey(int _x, int _y, int _l) : x(_x), y(_y), level(_l) {};
		ChunkKey(ChunkData *cd) : x(cd->x), y(cd->y), level(cd->level) {};
		ChunkKey() {};
	
		int x;
		int y;
		int level;
		
		bool operator()(const ChunkKey &l, const ChunkKey &r) const {
			return (l.x != r.x)
				? (l.x < r.x)
				: ((l.y != r.y) ? (l.y < r.y) : (l.level < r.level));
		}
		
		bool operator==(const ChunkKey &rhs) const {
			return (x == rhs.x) && (y == rhs.y) && (level == rhs.level);
		}
	};
	
	typedef std::map<ChunkKey, ChunkData*, ChunkKey> ChunkMap;
	
	void clearChunks(ChunkMap &map);
	
	int bytesPerChunk;
	int maxCachedChunkBytes;
	ChunkMap activeChunkData;
	ChunkMap cachedChunkData;
};


#endif /* __TERRAIN_H__ */

