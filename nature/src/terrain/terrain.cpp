#include <terrain/terrain.h>
#include <util.h>


Terrain::Terrain(HeightMap *hm) 
	: heightMap(hm), _size(hm->getWidth()), renderStep(0), 
	  showWireframe(false), wireframeThickness(1.0f), 
	  detailThreshold(0.05f), scale(1.0f),
	  maxCachedChunkBytes(8 << 24),
	  workerThreads(5)
{
	rootNode = new TerrainNode(this, ChunkKey(0, 0, 0));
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
		delete ((Chunk*) it.next());
	map.clear();
}


void Terrain::cleanupCachedChunks() {
	int bytesPerChunk = ChunkData::bytesPerChunk();
	int currSize = cachedChunkData.size() * bytesPerChunk;
/*
	printf("cleanupCachedChunks(): %d / %d kB (%d chunks total).\n", 
			currSize>>10, maxCachedChunkBytes>>10, activeChunkData.size()+cachedChunkData.size());
*/
	if (currSize >= maxCachedChunkBytes) {
		int toDelete = (currSize - maxCachedChunkBytes + bytesPerChunk-1) / bytesPerChunk;
		
		// gather all cached chunk data into list and sort them by last-used
		void** chunks = new void*[cachedChunkData.size()];
		int chunksSize = 0;
		for (ChunkMap::Iterator it(cachedChunkData); it.hasNext();)
			chunks[chunksSize++] = it.next();
		qsort(chunks, chunksSize, sizeof(void*), ChunkData::prevUsed_c);
		
		for (int i = 0; i < toDelete; i++) {
	//		printf("%d%c", allCachedChunks[i]->lastUsed, (i%10 == 9) ? '\n' : '\t');
			ChunkData *cd = (ChunkData*) chunks[i];
			cachedChunkData.remove(cd->key);
			delete cd;
		}
		
		delete chunks;
	//	printf("\ndeleted %d cached chunks (step=%d)\n", toDelete, renderStep);
	}
}


Chunk *Terrain::generateChunkData(Terrain *t, const ChunkKey &key) {
	return new ChunkData(t->heightMap, key, t->_size >> key.level, t->renderStep);
}


Chunk *Terrain::generateSurfaceChunk(Terrain *t, const ChunkKey &key) {
	return 0; // TODO
}


Chunk *Terrain::getChunk(const ChunkKey &key, ChunkMap &active, ChunkMap &cached, ChunkGenerator g, ChunkMap& jobs, bool wait) {
	// search active chunks first
	if (active.contains(key)) {
		return (Chunk*) active[key];
	}
	
	// if its in the cached chunks map, move it to the active chunks map
	if (cached.contains(key)) {
		Chunk *result = (Chunk*) cached[key];
		cached.remove(key);
		active[key] = result;
		return result;
	}
	
	// compute and return it?
	if (wait) {
		Chunk *result = g(this, key);
		active[key] = result;
		return result;
	}
	
	// if a job for the requested Chunk has already been issued, exit
	if (jobs.contains(key))
		return 0;
	
	// issue new job, insert into job list
	ChunkJob *newJob = new ChunkJob(key, this, g, cached, jobs);
	jobs[key] = newJob;
	jobsToDo.add(newJob);

	return 0;
}


void Terrain::releaseChunk(Chunk *chunk, ChunkMap &active, ChunkMap &cached) {
	const ChunkKey &key = chunk->key;
	
	if (active.contains(key)) {
		active.remove(key);
		cached[key] = chunk;
	}
}


ChunkData *Terrain::getChunkData(const ChunkKey &key, bool waitUntilComputed) {
	return (ChunkData*) getChunk(key, activeChunkData, cachedChunkData, 
			generateChunkData, chunkDataJobs, waitUntilComputed);
}


SurfaceChunk *Terrain::getSurfaceChunk(const ChunkKey &key, bool waitUntilComputed) {
	return (SurfaceChunk*) getChunk(key, activeSurfaceChunks, cachedSurfaceChunks, 
			generateSurfaceChunk, surfaceChunkJobs, waitUntilComputed);
}


void Terrain::releaseChunkData(ChunkData *data) {
	releaseChunk(data, activeChunkData, cachedChunkData);
}


void Terrain::releaseSurfaceChunk(SurfaceChunk *surface) {
	releaseChunk(surface, activeSurfaceChunks, cachedSurfaceChunks);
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
	int ix = (int) (x + _size/2);
	int iy = (int) (y + _size/2);
	
	if (ix < 0 || iy < 0 || ix >= _size || iy >= _size)
		return 0.0f;
	
	return scale * heightMap->at(ix, iy);
}


Terrain::ChunkJob::ChunkJob(const ChunkKey &k, Terrain *t, ChunkGenerator g, 
                                ChunkMap &into, ChunkMap &jobs)
	: key(k), chunk(0), terrain(t), generator(g), insertInto(into), jobList(jobs) {
}


void Terrain::ChunkJob::run() {
	chunk = generator(terrain, key);
}


void Terrain::ChunkJob::done() {
	if (insertInto.contains(key))
		delete chunk;
	else
		insertInto[key] = chunk;
	
	jobList.remove(key);
}

