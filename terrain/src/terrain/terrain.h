#ifndef __TERRAIN_H__
#define __TERRAIN_H__


namespace Terrain {
class Terrain;
};


#include "geometrychunk.h"
#include "heightmap.h"
#include "chunkdb.h"
#include "util/workerthread.h"

#include <vector>


namespace Terrain {


class Terrain {
	private:
		HeightMap *heightMap;
	
	//	std::vector<TerrainSurface*> _surfaces;
	
		// generate chunks with these methods
		static GeometryChunk *generateGeometryChunk(const Terrain *t, const ChunkKey &key);
	//	static Chunk *generateSurfaceChunk(Terrain *t, const ChunkKey &key);

		ChunkDB<GeometryChunk> *_geometryChunkDB;
	
		std::vector<WorkerThread*> workerThreads;
		JobQueue *chunkJobsToDo;
		JobQueue *chunkJobsDone;
		
	public:
		Terrain(HeightMap *hm);
		~Terrain();
	
		inline ChunkDB<GeometryChunk> *getGeometryChunkDB() { return _geometryChunkDB; };
		inline int size() const { return heightMap->size(); };
		inline float minHeight() const { return heightMap->minHeight(); };
		inline float maxHeight() const { return heightMap->maxHeight(); };
	
		float heightAt(float x, float y) const;
		void getNormalAt(float x, float y, float *dest) const;
		
		void checkFinishedJobs();
};


}


#endif /* __TERRAIN_H__ */

