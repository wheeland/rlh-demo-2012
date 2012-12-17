#ifndef __TERRAIN_H__
#define __TERRAIN_H__


namespace Terrain {
class Terrain;
};


#include "geometrychunk.h"
#include "surfacechunk.h"
#include "heightmap.h"
#include "chunkdb.h"
#include "util/workerthread.h"
#include "renderbackend.h"

#include <vector>


namespace Terrain {


class Terrain {
	private:
		HeightMap *heightMap;
	
		std::vector<Surface*> _surfaces;
	
		// generate chunks with these methods
		static GeometryChunk *generateGeometryChunk(const Terrain *t, const ChunkKey &key);
		static SurfaceChunk *generateSurfaceChunk(const Terrain *t, const ChunkKey &key);
		
		ChunkDB<GeometryChunk> *_geometryChunkDB;
		ChunkDB<SurfaceChunk> *_surfaceChunkDB;
	
		std::vector<WorkerThread*> workerThreads;
		JobQueue chunkJobsToDo;
		JobQueue chunkJobsDone;
		
	public:
		Terrain(HeightMap *hm, float texScale = 1.0f);
		~Terrain();
	
		inline ChunkDB<GeometryChunk> *getGeometryChunkDB() { return _geometryChunkDB; };
		inline ChunkDB<SurfaceChunk> *getSurfaceChunkDB() { return _surfaceChunkDB; };
		inline int size() const { return heightMap->size(); };
		inline float minHeight() const { return heightMap->minHeight(); };
		inline float maxHeight() const { return heightMap->maxHeight(); };
	
		float heightAt(float x, float y) const;
		float heightAndNormalAt(float x, float y, Vec3 &normal) const;
		Vec3 normalAt(float x, float y) const;
		
		void checkFinishedJobs();
};


}


#endif /* __TERRAIN_H__ */

