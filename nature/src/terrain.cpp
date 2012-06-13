#include "terrain.h"
#include "util.h"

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
}


Terrain::~Terrain() {
	delete rootNode;
	clearChunks(activeChunkData);
	clearChunks(cachedChunkData);
}


void Terrain::clearChunks(ChunkMap &map) {
	for (ChunkMap::iterator it = map.begin(); it != map.end(); it++) {
		delete it->second;
	}
	map.clear();
}


ChunkData *Terrain::getChunkData(int x, int y, int level) {
	// build chunk key
	ChunkKey key;
	key.x = x;
	key.y = y;
	key.level = level;
	
	ChunkMap::iterator it;
	
	// search active chunks first
	if ((it = activeChunkData.find(key)) != activeChunkData.end()) {
		return it->second;
	}
	
	// if its in the cached chunks map, move it to the active chunks map
	if ((it = cachedChunkData.find(key)) != cachedChunkData.end()) {
		cachedChunkData.erase(it);
		activeChunkData[key] = it->second;
		printf("can use cached chunk (%d %d %d)\n", x, y, level);
		return it->second;
	}
	
	// if its not available, we have to generate the chunk data
	ChunkData *cd = new ChunkData(heightMap, x, y, level);
	activeChunkData[key] = cd;
	return cd;
}


void Terrain::releaseChunkData(ChunkData *data) {
	// build chunk key
	ChunkKey key;
	key.x = data->x;
	key.y = data->y;
	key.level = data->level;
	
	ChunkMap::iterator it;
	
	if ((it = activeChunkData.find(key)) != activeChunkData.end()) {
		activeChunkData.erase(it);
		cachedChunkData[key] = data;
		data->lastUsed = renderStep;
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
	tro.frame = renderStep;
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
