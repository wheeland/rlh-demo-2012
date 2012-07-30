#include <terrain/terrain.h>
#include <util.h>


Terrain::Terrain(HeightMap *hm) 
	: heightMap(hm), _size(hm->getWidth()), renderStep(0), 
	  showWireframe(false), wireframeThickness(1.0f), 
	  detailThreshold(0.05f), scale(1.0f),
	  bytesPerChunk(ChunkData::bytesPerChunk()), maxCachedChunkBytes(8 << 24),
	  workerThreads(5),
	  chunkJobsHead(0)
{
	rootNode = new TerrainNode(this, ChunkKey(_size/2, _size/2, 0));
	workerThreads.add(new WorkerThread(jobsToDo, jobsDone));
}


Terrain::~Terrain() {
	delete rootNode;
	
	clearChunks(activeChunkData);
	clearChunks(cachedChunkData);
	
	for (int i = 0; i < workerThreads.size(); i++)
		delete workerThreads[i];
}


void Terrain::setWireframeMode(bool enabled, float thickness) {
	showWireframe = enabled;
	wireframeThickness = thickness;
}


void Terrain::clearChunks(ChunkMap &map) {
	ChunkMap::Iterator it(map);
	while (it.hasNext())
		delete it.next();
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
		for (ChunkMap::Iterator it(cachedChunkData); it.hasNext();) {
			allCachedChunks[index++] = it.next();
		}
	
		// sort list by last-used timestamp
//		std::sort(allCachedChunks, allCachedChunks+index, ChunkData::prevUsed);
		qsort(allCachedChunks, index, sizeof(ChunkData*), ChunkData::prevUsed_c);
		for (int i = 0; i < toDelete; i++) {
	//		printf("%d%c", allCachedChunks[i]->lastUsed, (i%10 == 9) ? '\n' : '\t');
			cachedChunkData.remove(allCachedChunks[i]->key);
			delete allCachedChunks[i];
		}
	//	printf("\ndeleted %d cached chunks (step=%d)\n", toDelete, renderStep);
	}
}


ChunkData *Terrain::generateChunkData(const ChunkKey &key) {
	ChunkData *result = new ChunkData(heightMap, key, _size >> key.level);
	result->lastUsed = renderStep;
	return result;
}


ChunkData *Terrain::getChunkData(const ChunkKey &key, bool waitUntilComputed) {
	// search active chunks first
	if (activeChunkData.contains(key)) {
		return activeChunkData[key];
	}
	
	// if its in the cached chunks map, move it to the active chunks map
	if (cachedChunkData.contains(key)) {
		ChunkData *result = cachedChunkData[key];
		cachedChunkData.remove(key);
		activeChunkData[key] = result;
		return result;
	}
	
	// compute and return it?
	if (waitUntilComputed) {
		ChunkData *result = generateChunkData(key);
		activeChunkData[key] = result;
		return result;
	}
	
	// if a job for the requested ChunkData has already been issued, exit
	for (ChunkDataJob *job = chunkJobsHead; job; job = job->next) {
		if (job->chunkKey() == key)
			return 0;
	}
	
	// issue new job, insert into job list
	ChunkDataJob *newJob = new ChunkDataJob(key, this);
	newJob->next = chunkJobsHead;
	if (chunkJobsHead) {
		chunkJobsHead->prev = newJob;
	}
	chunkJobsHead = newJob;
	jobsToDo.add(newJob);

	return 0;
}


void Terrain::releaseChunkData(ChunkData *data) {
	const ChunkKey &key = data->key;
	
	if (activeChunkData.contains(key)) {
		activeChunkData.remove(key);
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
	
	if (ix < 0 || iy < 0 || ix >= _size || iy >= _size)
		return 0.0f;
	
	return scale * heightMap->at(x, y);
}


Terrain::ChunkDataJob::ChunkDataJob(const ChunkKey &k, Terrain *t)
		: key(k), chunkData(0), terrain(t), prev(0), next(0) {
}


void Terrain::ChunkDataJob::run() {
	chunkData = terrain->generateChunkData(key);
}


void Terrain::ChunkDataJob::done() {
	if (terrain->cachedChunkData.contains(key))
		delete chunkData;
	else
		terrain->cachedChunkData[key] = chunkData;
	
	if (next)
		next->prev = prev;
	
	if (terrain->chunkJobsHead == this) {
		terrain->chunkJobsHead = next;
	} else {
		prev->next = next;
	}
}

