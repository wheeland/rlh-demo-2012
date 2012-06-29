#include "chunkdata.h"
#include "random.h"

#include <cstdio>
#include <cmath>
#include <cfloat>


int ChunkData::bytesPerChunk() {
	int size = 0;
	
	size += (CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3 * sizeof(float);
	size += (CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3 * sizeof(float);
	size += (CHUNK_SIZE+1) * (CHUNK_SIZE+1) * 2 * sizeof(short);
	size += (CHUNK_SIZE+1) * CHUNK_SIZE * 2 * sizeof(short);
	size += 8*CHUNK_SIZE + 2 * sizeof(short);
	
	return size + sizeof(ChunkData);
}


bool ChunkData::prevUsed(const ChunkData *d1, const ChunkData *d2) {
	return d1->lastUsed < d2->lastUsed;
}


ChunkData::ChunkData(HeightMap *map, int x, int y, int level, float scale) {
	this->x = x;
	this->y = y;
	this->level = level;
	lastUsed = 0;
	
	vertices.reserve((CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3);
	normals.reserve((CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3);
	wireframeIndices.reserve((CHUNK_SIZE+1) * (CHUNK_SIZE+1) * 2);
	terrainIndices.reserve((CHUNK_SIZE+1) * CHUNK_SIZE * 2);
	ribbonIndices.reserve(8*CHUNK_SIZE + 2);
	
	Random random(x+y+level);
	
	// create terrain vertices
	float lowest = FLT_MAX;		// lowest terrain height
	float highest = -FLT_MAX;		// highest terrain height
	for (int j = 0; j <= CHUNK_SIZE; j++) {
		for (int i = 0; i <= CHUNK_SIZE; i++) {
			int posX = x + (i << level);
			int posY = y + (j << level);
			
			float height = scale * map->at(posX, posY);
			if (lowest > height)
				lowest = height;
			if (highest < height)
				highest = height;
			
			addToVector(vertices, i, j, height);	
				
			Vec3 &normal = map->normalAt(posX, posY);
			addToVector(normals, normal.x, normal.y, normal.z);
		}
	}
	
	// create ribbon vertices
	float lowHeight = lowest - (highest-lowest) / 8.0f;
	for (int i = 0; i <= CHUNK_SIZE; i++) {
		addToVector(vertices, i, 0, lowHeight);
		addToVector(vertices, CHUNK_SIZE, i, lowHeight);
		addToVector(vertices, CHUNK_SIZE-i, CHUNK_SIZE, lowHeight);
		addToVector(vertices, 0, CHUNK_SIZE-i, lowHeight);
		addToVector(normals, 0, 0, 1);
		addToVector(normals, 0, 0, 1);
		addToVector(normals, 0, 0, 1);
		addToVector(normals, 0, 0, 1);
	}
	
	// create index array for the terrain
	for (int j = 0; j < CHUNK_SIZE/2; j++) {
		for (int i = 0; i <= CHUNK_SIZE; i++) {
			terrainIndices.push_back(i + (CHUNK_SIZE+1) * j*2);
			terrainIndices.push_back(i + (CHUNK_SIZE+1) * (j*2+1));
		}
		for (int i = CHUNK_SIZE; i >= 0; i--) {
			terrainIndices.push_back(i + (CHUNK_SIZE+1) * (j*2+1));
			terrainIndices.push_back(i + (CHUNK_SIZE+1) * (j*2+2));
		}
	}
	
	// create index array for the ribbon
	int base = (CHUNK_SIZE+1) * (CHUNK_SIZE+1);
	for (int i = 0; i <= 4*CHUNK_SIZE; i++) {
		int side = (i / CHUNK_SIZE) % 4;
		int which (i % CHUNK_SIZE);
		
		// underground vertex
		ribbonIndices.push_back(base + which*4 + side);
		
		// ground vertex
		int rx, ry;
		if (side == 0) {
			rx = which;
			ry = 0;
		} else if (side == 1) {
			rx = CHUNK_SIZE;
			ry = which;
		} else if (side == 2) {
			rx = CHUNK_SIZE - which;
			ry = CHUNK_SIZE;
		} else if (side == 3) {
			rx = 0;
			ry = CHUNK_SIZE-which;
		}
		ribbonIndices.push_back(rx + (CHUNK_SIZE+1)*ry);
	}
	
	// create index array for the wireframe view of the terrain
	for (int j = 0; j <= CHUNK_SIZE; j++) {
		int start = (j & 1) ? CHUNK_SIZE : 0;
		int step = (j & 1) ? -1 : 1;
		int stop = (j & 1) ? -1 : (CHUNK_SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.push_back(i + (CHUNK_SIZE+1) * j);
	}
	for (int j = CHUNK_SIZE; j >= 0; j--) {
		int start = !(j & 1) ? CHUNK_SIZE : 0;
		int step = !(j & 1) ? -1 : 1;
		int stop = !(j & 1) ? -1 : (CHUNK_SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.push_back(j + (CHUNK_SIZE+1) * i);
	}
}


void ChunkData::addToVector(std::vector<float> &vec, float x, float y, float z) {
	vec.push_back(x);
	vec.push_back(y);
	vec.push_back(z);
};


Vec3 ChunkData::getVertToVertNormal(HeightMap *map, int x1, int y1, int x2, int y2) {
	if (!map->coordValid(x1, y1) || !map->coordValid(x2, y2))
		return Vec3();

	// TODO: performanter
	Vec3 fromto = Vec3(x2-x1, y2-y1, map->at(x2, y2) - map->at(x1, y1));
	Vec3 left = Vec3(y1-y2, x2-x1, 0);
	Vec3 result = (fromto ^ left);
	result.z /= 3;
	return result.normalized();
}
