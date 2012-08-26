#include <terrain/terrain.h>
#include <util.h>

#include <cmath>


Terrain::Terrain(HeightMap *hm) 
	: heightMap(hm), _size(hm->getWidth()), renderStep(0), 
	  showWireframe(false), wireframeThickness(1.0f), 
	  detailThreshold(0.05f), scale(1.0f),
	  maxCachedChunkBytes(32 << 20),
	  workerThreads(5)
{
	rootNode = new TerrainNode(this, ChunkKey(0, 0, 0));
	workerThreads.add(new WorkerThread(jobsToDo, jobsDone));
	
	_surfaceTextures.add(Texture2D::fromFile("data/grass.jpg"));
	_surfaceTextures.add(Texture2D::fromFile("data/rock.jpg"));
	_surfaceTextures.add(Texture2D::fromFile("data/snow.jpg"));
	
	// intensity maps
	Bitmap *grassIntensity = new Bitmap(_size+1, _size+1, 1);
	Bitmap *rockIntensity = new Bitmap(_size+1, _size+1, 1);
	Bitmap *snowIntensity = new Bitmap(_size+1, _size+1, 1);
	unsigned char *ptrGrass = grassIntensity->pixels();
	unsigned char *ptrRock = rockIntensity->pixels();
	unsigned char *ptrSnow = snowIntensity->pixels();
	
	float grassMin = hm->minHeight() + hm->heightRange() * 0.1f;
	float grassRange = hm->heightRange() * 0.6f;
	float snowMin = hm->minHeight() + hm->heightRange() * 0.85f;
	float snowRange = hm->heightRange() * 0.3f;
	
	for (int j = 0; j <= _size; j++) {
		for (int i = 0; i <= _size; i++) {
			float height = hm->at(i, j);
			float steep = 1.0f - hm->normalAt(i, j) * Vec3(0,0,1);
			
			// ROCK
			float rockVal = 0.05 + 0.95*sqrt(steep);
			*(ptrRock++) = (rockVal > 0) ? rockVal*250 : 0;
			
			// GRASS
			float relHeight = (height - grassMin) / grassRange - 0.5f;
			float val = 1.0f - 4*relHeight*relHeight;
			if (relHeight > -0.3f && relHeight < 0.3f)
				val = 1.0f;
			else
				val = 1.0f - (fabs(relHeight) - 0.3f) * 5;

			*(ptrGrass++) = (val > 0) ? val*100 : 0;
			
			// SNOW
			float snowRel = (height - snowMin) / snowRange;
			snowRel -= 2*steep;
			if (snowRel > 1)
				snowRel = 1;
			*(ptrSnow++) = (snowRel > 0) ? 100+snowRel*150 : 0;
		}
	}
	
	_surfaces.add(new TerrainSurface(grassIntensity, _surfaceTextures[0], 20.0f));
	_surfaces.add(new TerrainSurface(rockIntensity, _surfaceTextures[1], 25.0f));
	_surfaces.add(new TerrainSurface(snowIntensity, _surfaceTextures[2], 20.0f));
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


unsigned int Terrain::removeLRU(ChunkMap &map, unsigned int maxSize) {
	void **chunks = new void*[map.size()];
	unsigned int currIndex = 0, totalSize = 0, currSize;
	
	// gather all chunks
	for (ChunkMap::Iterator it(map); it.hasNext();) {
		Chunk *c = (Chunk*) it.next();
		chunks[currIndex++] = c;
		totalSize += c->memorySize();
	}
	qsort(chunks, currIndex, sizeof(void*), Chunk::prevUsed_c);
	
	// delete oldest chunks, until memory bound is reached
	currIndex = 0;
	currSize = totalSize;
	while (currSize > maxSize) {
		Chunk *c = (Chunk*) chunks[currIndex++];
		map.remove(c->key);
		currSize -= c->memorySize();
		delete c;
	}
	
	delete [] chunks;
	return totalSize;
}


void Terrain::cleanupCachedChunks() {
	removeLRU(cachedChunkData, maxCachedChunkBytes);
	removeLRU(cachedSurfaceChunks, maxCachedChunkBytes);
}


Chunk *Terrain::generateChunkData(Terrain *t, const ChunkKey &key) {
	return new ChunkData(t->heightMap, key, t->renderStep);
}


Chunk *Terrain::generateSurfaceChunk(Terrain *t, const ChunkKey &key) {
	return new SurfaceChunk(t->_surfaces, key, t->renderStep);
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


ChunkData *Terrain::getChunkData(const ChunkKey &key, bool waitUntilComputed) {
	return (ChunkData*) getChunk(key, activeChunkData, cachedChunkData, 
			generateChunkData, chunkDataJobs, waitUntilComputed);
}


SurfaceChunk *Terrain::getSurfaceChunk(const ChunkKey &key, bool waitUntilComputed) {
	const ChunkKey k = (key.level % 2) ? key.parentKey() : key;
	return (SurfaceChunk*) getChunk(k, activeSurfaceChunks, cachedSurfaceChunks, 
			generateSurfaceChunk, surfaceChunkJobs, waitUntilComputed);
}


void Terrain::releaseChunkData(ChunkData *data) {
	const ChunkKey &key = data->key;
	
	if (activeChunkData.contains(key)) {
		activeChunkData.remove(key);
		cachedChunkData[key] = data;
	}
}


void Terrain::releaseSurfaceChunk(SurfaceChunk *surface) {
	const ChunkKey &key = surface->key;
	
	if (surface->refCount() <= 0 && activeSurfaceChunks.contains(key)) {
		activeSurfaceChunks.remove(key);
		cachedSurfaceChunks[key] = surface;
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
	ShaderProgram::unbind();
}


float Terrain::heightAt(float x, float y) {
	int ix = (int) x;
	int iy = (int) y;
	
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

