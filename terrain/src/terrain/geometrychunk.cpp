#include "geometrychunk.h"
#include "terrain.h"

#include <cmath>
#include <cfloat>


namespace Terrain {


GeometryChunk::GeometryChunk(const Terrain *terrain, const ChunkKey &k, int lUsed, float scale)
	: Chunk(k, lUsed)
{
	// reserve enough space
	vertices.reserve((SIZE+1) * (SIZE+5) * 3);
	normals.reserve((SIZE+1) * (SIZE+5) * 3);
	terrainIndices.reserve((SIZE+1) * SIZE * 2);
	ribbonIndices.reserve(8*SIZE + 2);
	wireframeIndices.reserve((SIZE+1) * (SIZE+1) * 2);
	
	float x1, y1, totalSize;
	getAbsolutes((float) terrain->size(), x1, y1, totalSize);
	float horscale = totalSize / (float)SIZE;
	
	// create terrain vertices
	float lowest = FLT_MAX;			// lowest terrain height
	float highest = -FLT_MAX;		// highest terrain height
	for (int j = 0; j <= SIZE; j++) {
		for (int i = 0; i <= SIZE; i++) {
			float posX = x1 + (float)i * horscale;
			float posY = y1 + (float)j * horscale;
			
			float height = scale * terrain->heightAt(posX, posY);
			if (lowest > height)
				lowest = height;
			if (highest < height)
				highest = height;
			
			addToVector(vertices, i, j, height);
			Vec3 normal = terrain->normalAt(posX, posY);
			addToVector(normals, normal.x, normal.y, normal.z);
		}
	}
	
	// create ribbon vertices
	float lowHeight = lowest - (highest-lowest) / 8.0f;
	for (int i = 0; i <= SIZE; i++) {
		addToVector(vertices, i, 0, lowHeight);
		addToVector(vertices, SIZE, i, lowHeight);
		addToVector(vertices, SIZE-i, SIZE, lowHeight);
		addToVector(vertices, 0, SIZE-i, lowHeight);
		
		addNormalToVector(normals, i, 0);
		addNormalToVector(normals, SIZE, i);
		addNormalToVector(normals, SIZE-i, SIZE);
		addNormalToVector(normals, 0, SIZE-i);
	}
	
	// create index array for the terrain
	for (int j = 0; j < SIZE/2; j++) {
		for (int i = 0; i <= SIZE; i++) {
			terrainIndices.push_back(i + (SIZE+1) * j*2);
			terrainIndices.push_back(i + (SIZE+1) * (j*2+1));
		}
		for (int i = SIZE; i >= 0; i--) {
			terrainIndices.push_back(i + (SIZE+1) * (j*2+1));
			terrainIndices.push_back(i + (SIZE+1) * (j*2+2));
		}
	}
	
	// create index array for the ribbon
	int base = (SIZE+1) * (SIZE+1);
	for (int i = 0; i <= 4*SIZE; i++) {
		int side = (i / SIZE) % 4;
		int which (i % SIZE);
		
		// underground vertex
		ribbonIndices.push_back(base + which*4 + side);
		
		// ground vertex
		int rx, ry;
		if (side == 0) {
			rx = which;
			ry = 0;
		} else if (side == 1) {
			rx = SIZE;
			ry = which;
		} else if (side == 2) {
			rx = SIZE - which;
			ry = SIZE;
		} else if (side == 3) {
			rx = 0;
			ry = SIZE-which;
		}
		ribbonIndices.push_back(rx + (SIZE+1)*ry);
	}
	
	// create index array for the wireframe view of the terrain
	for (int j = 0; j <= SIZE; j++) {
		int start = (j & 1) ? SIZE : 0;
		int step = (j & 1) ? -1 : 1;
		int stop = (j & 1) ? -1 : (SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.push_back(i + (SIZE+1) * j);
	}
	for (int j = SIZE; j >= 0; j--) {
		int start = !(j & 1) ? SIZE : 0;
		int step = !(j & 1) ? -1 : 1;
		int stop = !(j & 1) ? -1 : (SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.push_back(j + (SIZE+1) * i);
	}
}


}
