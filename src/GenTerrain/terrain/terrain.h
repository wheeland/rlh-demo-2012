#ifndef __TERRAIN_H__
#define __TERRAIN_H__


namespace Terrain {
class Terrain;
};


#include "geometrychunk.h"
#include "surfacechunk.h"
#include "heightmap.h"
#include "chunkdb.h"
#include "renderbackend.h"
#include "RlhUtil/workerthread.h"
#include "bitmap.h"

#include <vector>


namespace Terrain {


class Terrain {
	private:
		HeightMap *heightMap;
	
		std::vector<Surface*> _surfaces;
		
		Bitmap *_precipitationMap;
		void buildPrecipitationMap(unsigned int size, float loss, float waterHeight, float cloudBlockHeight);
	
		// generate chunks with these methods
		static GeometryChunk *generateGeometryChunk(const Terrain *t, const ChunkKey &key);
		static SurfaceChunk *generateSurfaceChunk(const Terrain *t, const ChunkKey &key);
		
		ChunkDB<GeometryChunk> *_geometryChunkDB;
		ChunkDB<SurfaceChunk> *_surfaceChunkDB;
	
		std::vector<RlhUtil::WorkerThread*> workerThreads;
		RlhUtil::JobQueue chunkJobsToDo;
		RlhUtil::JobQueue chunkJobsDone;
		
	public:
		Terrain(HeightMap *hm, float texScale = 1.0f);
		~Terrain();
	
		inline float totalSize() const { return heightMap->totalSize(); };
		inline const HeightMap *getHeightMap() const { return heightMap; };
		inline ChunkDB<GeometryChunk> *getGeometryChunkDB() { return _geometryChunkDB; };
		inline ChunkDB<SurfaceChunk> *getSurfaceChunkDB() { return _surfaceChunkDB; };
		
		void erode(int count = 1);
	
		void checkFinishedJobs();
		const Bitmap* getPrecipitation() const { return _precipitationMap; };
};


}


#endif /* __TERRAIN_H__ */

