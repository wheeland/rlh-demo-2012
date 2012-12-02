#include "terrain.h"
#include "util/workerthread.h"

#include <cmath>


namespace Terrain {


Terrain::Terrain(HeightMap *hm)
	:	heightMap(hm)
	,	chunkJobsToDo(new JobQueue())
	,	chunkJobsDone(new JobQueue())
{
	_geometryChunkDB = new ChunkDB<GeometryChunk>(this, generateGeometryChunk, chunkJobsToDo);
	
	// create worker thread to process chunk requests in ChunkDB's
	workerThreads.push_back(new WorkerThread(*chunkJobsToDo, *chunkJobsDone));
}


GeometryChunk *Terrain::generateGeometryChunk(const Terrain *t, const ChunkKey &key) {
	return new GeometryChunk(t, key);
}


float Terrain::heightAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size() || iy >= size())
		return 0.0f;

	return heightMap->at(ix, iy);
}


void Terrain::getNormalAt(float x, float y, float *dest) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size() || iy >= size()) {
		dest[0] = dest[1] = 0.0f;
		dest[2] = 1.0f;
	} else {
		heightMap->getNormalAt(ix, iy, dest);
	}
}


void Terrain::checkFinishedJobs() {
	Job *job;
	
	while (chunkJobsDone->tryGet(job))
		job->done();
}

}

