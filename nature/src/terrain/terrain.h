#ifndef __TERRAIN_H__
#define __TERRAIN_H__


class Terrain;
struct TerrainRenderOptions;


#include <terrain/heightmap.h>
#include <terrain/terrainnode.h>
#include <terrain/chunkdata.h>
#include <terrain/chunkmapping.h>
#include <terrain/surfacechunk.h>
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
	
	// Chunk management:
	ChunkData *getChunkData(const ChunkKey &key, bool waitUntilComputed = true);
	SurfaceChunk *getSurfaceChunk(const ChunkKey &key, bool waitUntilComputed = true);
	void releaseChunkData(ChunkData *data);
	void releaseSurfaceChunk(SurfaceChunk *data);
	void cleanupCachedChunks();
	
	void render(Vec3 eyePos);
	inline int size() const { return _size; };
	float heightAt(float x, float y);

	void setWireframeMode(bool enabled, float thickness = 1.0f);	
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
	
	// generate chunks with these methods
	typedef Chunk* (*ChunkGenerator)(Terrain*, const ChunkKey&);
	static Chunk *generateChunkData(Terrain *t, const ChunkKey &key);
	static Chunk *generateSurfaceChunk(Terrain *t, const ChunkKey &key);
	
	// Methods for Chunk caching mechanism
	static void clearChunks(ChunkMap &map);
	Chunk *getChunk(const ChunkKey &key, ChunkMap &active, ChunkMap &cached, ChunkGenerator g, ChunkMap& jobs, bool wait);
	static void releaseChunk(Chunk *chunk, ChunkMap &active, ChunkMap &cached);
	
	// job to retrieve Chunk in a seperate thread, if requested
	class ChunkJob : public Job {
	protected:
		ChunkKey key;
		Chunk *chunk;
		Terrain *terrain;
		ChunkGenerator generator;
		ChunkMap &insertInto;
		ChunkMap &jobList;
		
	public:
		ChunkJob(const ChunkKey &k, Terrain *t, ChunkGenerator g, ChunkMap &into, ChunkMap &jobs);
		virtual void run();
		virtual void done();
	};

	int maxCachedChunkBytes;
	ChunkMap activeChunkData;
	ChunkMap cachedChunkData;
	ChunkMap chunkDataJobs;

	ChunkMap activeSurfaceChunks;
	ChunkMap cachedSurfaceChunks;
	ChunkMap surfaceChunkJobs;
	
	JobQueue jobsToDo;
	JobQueue jobsDone;
	SimpleList<WorkerThread*> workerThreads;
};


#endif /* __TERRAIN_H__ */

