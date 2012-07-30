#ifndef __TERRAIN_H__
#define __TERRAIN_H__


class Terrain;
struct TerrainRenderOptions;


#include <terrain/heightmap.h>
#include <terrain/terrainnode.h>
#include <terrain/chunkdata.h>
#include <terrain/chunkmapping.h>
#include <vec3.h>

#include <system/job.h>
#include <system/workerthread.h>
#include <containers/simplelist.h>
#include <containers/treemap.h>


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
	
	ChunkData *getChunkData(const ChunkKey &key, bool waitUntilComputed = true);
	
	void releaseChunkData(ChunkData *data);
	void cleanupCachedChunks();
	
	void setWireframeMode(bool enabled, float thickness = 1.0f);
	
	void render(Vec3 eyePos);
	inline int size() const { return _size; };
	float heightAt(float x, float y);
	
	float detailThreshold;

protected:
	HeightMap *heightMap;
	TerrainNode *rootNode;
	float scale;
	int _size;

private:
	// render options
	int renderStep;
	bool showWireframe;
	float wireframeThickness;
	
	// job to retrieve ChunkData in a seperate thread, if requested
	class ChunkDataJob : public Job {
	protected:
		ChunkKey key;
		ChunkData *chunkData;
		Terrain *terrain;
	public:
		ChunkDataJob(const ChunkKey &k, Terrain *t);
		
		ChunkDataJob *prev;
		ChunkDataJob *next;
		inline const ChunkKey& chunkKey() { return key; };
		virtual void run();
		virtual void done();
	};
/*
	// job to retrieve DetailTextureChunks in a seperate thread 
	class DetailTextureChunkJob : public Job {
	protected:
		int x;
		int y;
		int level;
		Terrain *terrain;
		DetailTextureChunk *result;
	public:
		DetailTextureChunkJob(int _x, int _y, int _level, Terrain *t);
	};
*/	
	typedef TreeMap<ChunkKey, ChunkData*> ChunkMap;
	
	void clearChunks(ChunkMap &map);
	ChunkData *generateChunkData(const ChunkKey &key);
	
	int bytesPerChunk;
	int maxCachedChunkBytes;
	ChunkMap activeChunkData;
	ChunkMap cachedChunkData;
	
	JobQueue jobsToDo;
	JobQueue jobsDone;
	SimpleList<WorkerThread*> workerThreads;
	ChunkDataJob *chunkJobsHead;
};


#endif /* __TERRAIN_H__ */

