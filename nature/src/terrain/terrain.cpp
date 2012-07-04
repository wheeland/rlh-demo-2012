#include "terrain.h"
#include "util.h"

#include <algorithm>


Terrain::Terrain(HeightMap *hm) {	
	heightMap = hm;
	size = hm->getWidth();
	
	renderStep = 0;
	showWireframe = false;
	wireframeThickness = 1.0f;
	detailThreshold = 0.05f;
	scale = 1.0f;
	
	rootNode = new TerrainNode(this);
	
	bytesPerChunk = ChunkData::bytesPerChunk();
	maxCachedChunkBytes = 8 << 20;
	
	workerThreads = SimpleList<WorkerThread*>(5);
	workerThreads.add(new WorkerThread(jobsToDo, jobsDone));
}


Terrain::~Terrain() {
	delete rootNode;
	clearChunks(activeChunkData);
	clearChunks(cachedChunkData);
}


void Terrain::setWireframeMode(bool enabled, float thickness) {
	showWireframe = enabled;
	wireframeThickness = thickness;
}


void Terrain::clearChunks(ChunkMap &map) {
	for (ChunkMap::iterator it = map.begin(); it != map.end(); it++) {
		delete it->second;
	}
	map.clear();
}


void Terrain::cleanupCachedChunks() {
	int currSize = cachedChunkData.size() * bytesPerChunk;
/*
	printf("cleanupCachedChunks(): %d / %d kB (%d chunks total).\n", 
			currSize>>10, maxCachedChunkBytes>>10, activeChunkData.size()+cachedChunkData.size());
*/
	if (currSize >= maxCachedChunkBytes) {
		int toDelete = (currSize - maxCachedChunkBytes + bytesPerChunk-1) / bytesPerChunk;
	
		// gather all cached chunk data into list
		ChunkData **allCachedChunks = new ChunkData*[cachedChunkData.size()];
		int index = 0;
		for (ChunkMap::iterator it = cachedChunkData.begin(); it != cachedChunkData.end(); it++) {
			allCachedChunks[index++] = it->second;
		}
	
		// sort list by last-used timestamp
		std::sort(allCachedChunks, allCachedChunks+index, ChunkData::prevUsed);
		for (int i = 0; i < toDelete; i++) {
	//		printf("%d%c", allCachedChunks[i]->lastUsed, (i%10 == 9) ? '\n' : '\t');
			cachedChunkData.erase(ChunkKey(allCachedChunks[i]));
			delete allCachedChunks[i];
		}
	//	printf("\ndeleted %d cached chunks (step=%d)\n", toDelete, renderStep);
	}
}


ChunkData *Terrain::generateChunkData(const ChunkKey &key) {
	ChunkData *result = new ChunkData(heightMap, key.x, key.y, key.level);
	result->lastUsed = renderStep;
	return result;
}


ChunkData *Terrain::hasChunkData(int x, int y, int level) {
	ChunkKey key(x, y, level);
	ChunkMap::iterator it;
	
	// search active chunks first
	if ((it = activeChunkData.find(key)) != activeChunkData.end()) {
		return it->second;
	}
	
	// if its in the cached chunks map, move it to the active chunks map
	if ((it = cachedChunkData.find(key)) != cachedChunkData.end()) {
		ChunkData *result = it->second;
		cachedChunkData.erase(it);
		activeChunkData[key] = result;
		return result;
	}
	
	return 0;
}


ChunkData *Terrain::getChunkData(int x, int y, int level) {
	ChunkData *result = hasChunkData(x, y, level);

	if (!result) {
		ChunkKey key(x, y, level);
		result = generateChunkData(key);
		activeChunkData[key] = result;
	}
	
	return result;
}


ChunkData *Terrain::tryGetChunkData(int x, int y, int level) {
	ChunkData *data = hasChunkData(x, y, level);
	
	if (data)
		return data;
	
	// issue a job to generate the chunkData, if one hasn't already been started
	ChunkKey key(x, y, level);
	if (activeChunkJobs[key] == 0)
		activeChunkJobs[key] = new ChunkDataJob(key, this);
	return 0;
}


void Terrain::releaseChunkData(ChunkData *data) {
	ChunkMap::iterator it;
	ChunkKey key(data);
	
	if ((it = activeChunkData.find(key)) != activeChunkData.end()) {
		activeChunkData.erase(it);
		cachedChunkData[key] = data;
	}
}


void Terrain::render(Vec3 eyePos) {
	TerrainRenderOptions tro;
	tro.eyePos = eyePos;
	tro.showWireframe = showWireframe;
	tro.wireframeThickness = wireframeThickness;
	tro.threshold = detailThreshold;
	tro.frame = renderStep++;
	tro.showNormals = false;
	
	// see if new ChunkData's are ready
	Job *job;
	while (jobsDone.tryGet(job, 0)) {
		job->done();
		delete job;
	}
	
	rootNode->render(&tro);
}


float Terrain::heightAt(float x, float y) {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size || iy >= size)
		return 0.0f;
	
	return scale * heightMap->at(x, y);
}


Terrain::ChunkDataJob::ChunkDataJob(ChunkKey &k, Terrain *t)
		: key(k), chunkData(0), terrain(t) {
	terrain->activeChunkJobs[key] = this;
	terrain->jobsToDo.add(this);
}


void Terrain::ChunkDataJob::run() {
	chunkData = terrain->generateChunkData(key);
}


void Terrain::ChunkDataJob::done() {
	if (terrain->cachedChunkData[key] != 0)
		delete chunkData;
	else
		terrain->cachedChunkData[key] = chunkData;
	terrain->activeChunkJobs.erase(key);
}

