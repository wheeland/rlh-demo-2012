#include "terrain.h"
#include "util.h"

#include <algorithm>

#include <SDL/SDL_image.h>


Terrain::Terrain(HeightMap *hm) {	
	heightMap = hm;
	size = hm->getWidth();
	
	SDL_Surface *surface = IMG_Load("data/rock.jpg");
	texture = generateTexture(surface);
	SDL_FreeSurface(surface);

	renderStep = 0;
	showWireframe = false;
	wireframeThickness = 1.0f;
	detailThreshold = 0.05f;
	scale = 1.0f;
	
	rootNode = new TerrainNode(this);
	
	bytesPerChunk = ChunkData::bytesPerChunk();
	maxCachedChunkBytes = 8 << 20;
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
	if (currSize < maxCachedChunkBytes)
		return;
	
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


ChunkData *Terrain::getChunkData(int x, int y, int level) {
	ChunkMap::iterator it;
	ChunkKey key(x, y, level);
	
	// search active chunks first
	if ((it = activeChunkData.find(key)) != activeChunkData.end()) {
		return it->second;
	}
	
	// if its in the cached chunks map, move it to the active chunks map
	if ((it = cachedChunkData.find(key)) != cachedChunkData.end()) {
		ChunkData *data = it->second;
		cachedChunkData.erase(it);
		activeChunkData[key] = data;
		return data;
	}
	
	// if its not available, we have to generate the chunk data
	ChunkData *cd = new ChunkData(heightMap, x, y, level);
	activeChunkData[key] = cd;
	return cd;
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
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texture);
	
	TerrainRenderOptions tro;
	tro.eyePos = eyePos;
	tro.showWireframe = showWireframe;
	tro.wireframeThickness = wireframeThickness;
	tro.threshold = detailThreshold;
	tro.frame = renderStep++;
	tro.showNormals = false;
	
	rootNode->render(&tro);
}


float Terrain::heightAt(float x, float y) {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size || iy >= size)
		return 0.0f;
	
	return scale * heightMap->at(x, y);
}
