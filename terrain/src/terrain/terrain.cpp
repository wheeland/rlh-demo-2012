#include "terrain.h"
#include "util/workerthread.h"

#include <cmath>
#include <cstring>
#include <cstdlib>


namespace Terrain {


Terrain::Terrain(HeightMap *hm)
	:	heightMap(hm)
	,	chunkJobsToDo(new JobQueue())
	,	chunkJobsDone(new JobQueue())
{
	_geometryChunkDB = new ChunkDB<GeometryChunk>(this, generateGeometryChunk, chunkJobsToDo);
	_surfaceChunkDB = new ChunkDB<SurfaceChunk>(this, generateSurfaceChunk, chunkJobsToDo, 2);
	
	// create worker thread to process chunk requests in ChunkDB's
	workerThreads.push_back(new WorkerThread(*chunkJobsToDo, *chunkJobsDone));
	
	// test: create new surface
	Bitmap *bm = new Bitmap(1024,1024,1);
	for (int i = 0; i < 1024; i++)
		 for (int j = 0; j < 1024; j++) {
		 	int dx = (i % 160) - 80;
		 	int dy = (j % 160) - 80;
		 	float val = (dx*dx + dy*dy) / 13000.0f;
		 	val = i/1024.0f;
			bm->pixels()[i+1024*j] = 255*val;
		}
	
	Texture *tex = TextureManager::instance()->loadTexture("data/foo.jpg");
	tex->wrapRepeat();
	_surfaces.push_back(new Surface(bm, tex, 128));
}


GeometryChunk *Terrain::generateGeometryChunk(const Terrain *t, const ChunkKey &key) {
	return new GeometryChunk(t, key);
}


SurfaceChunk *Terrain::generateSurfaceChunk(const Terrain *t, const ChunkKey &key) {
	return new SurfaceChunk(t->_surfaces, key);
}


float Terrain::heightAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix > size() || iy > size())
		return 0.0f;

	return heightMap->at(ix, iy);
}


Vec3 Terrain::getNormalAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix > size() || iy > size()) {
		return Vec3(0, 0, 1);
	} else {
		return heightMap->getNormalAt(ix, iy);
	}
}


void Terrain::checkFinishedJobs() {
	Job *job;
	
	while (chunkJobsDone->tryGet(job))
		job->done();
}

}

