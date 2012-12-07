#include <terrain/chunkdata.h>
#include <vec3.h>

#include <cmath>
#include <cfloat>


int ChunkData::memorySize() const {
	return 
		(CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3 * sizeof(float)
#ifdef CALC_TERRAIN_NORMALS
		+ (CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3 * sizeof(float)	// normals array
#endif
		+ (CHUNK_SIZE+1) * (CHUNK_SIZE+1) * 2 * sizeof(short)
		+ (CHUNK_SIZE+1) * CHUNK_SIZE * 2 * sizeof(short)
		+ 8*CHUNK_SIZE + 2 * sizeof(short)
		+ sizeof(ChunkData);
}


ChunkData::ChunkData(HeightMap *map, const ChunkKey &k, int lUsed, float scale)
	: Chunk(k, lUsed),
	  vertices((CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3),
#ifdef CALC_TERRAIN_NORMALS
	  normals((CHUNK_SIZE+1) * (CHUNK_SIZE+5) * 3),
#endif
	  wireframeIndices((CHUNK_SIZE+1) * (CHUNK_SIZE+1) * 2),
	  terrainIndices((CHUNK_SIZE+1) * CHUNK_SIZE * 2),
	  ribbonIndices(8*CHUNK_SIZE + 2)
{
	int x1, y1, totalSize;
	key.getAbsolutes(map->getWidth(), x1, y1, totalSize);
	int horscale = totalSize / CHUNK_SIZE;
	
	// create terrain vertices
	float lowest = FLT_MAX;		// lowest terrain height
	float highest = -FLT_MAX;		// highest terrain height
	for (int j = 0; j <= CHUNK_SIZE; j++) {
		for (int i = 0; i <= CHUNK_SIZE; i++) {
			int posX = x1 + i * horscale;
			int posY = y1 + j * horscale;
			
			float height = scale * map->at(posX, posY);
			if (lowest > height)
				lowest = height;
			if (highest < height)
				highest = height;
			
			addToVector(vertices, i, j, height);	
				
#ifdef CALC_TERRAIN_NORMALS
			Vec3 &normal = map->normalAt(posX, posY);
			addToVector(normals, normal.x, normal.y, normal.z);
#endif
		}
	}
	
	// create ribbon vertices
	float lowHeight = lowest - (highest-lowest) / 8.0f;
	for (int i = 0; i <= CHUNK_SIZE; i++) {
		addToVector(vertices, i, 0, lowHeight);
		addToVector(vertices, CHUNK_SIZE, i, lowHeight);
		addToVector(vertices, CHUNK_SIZE-i, CHUNK_SIZE, lowHeight);
		addToVector(vertices, 0, CHUNK_SIZE-i, lowHeight);
#ifdef CALC_TERRAIN_NORMALS
		addNormalToVector(normals, i, 0);
		addNormalToVector(normals, CHUNK_SIZE, i);
		addNormalToVector(normals, CHUNK_SIZE-i, CHUNK_SIZE);
		addNormalToVector(normals, 0, CHUNK_SIZE-i);
#endif
	}
	
	// create index array for the terrain
	for (int j = 0; j < CHUNK_SIZE/2; j++) {
		for (int i = 0; i <= CHUNK_SIZE; i++) {
			terrainIndices.add(i + (CHUNK_SIZE+1) * j*2);
			terrainIndices.add(i + (CHUNK_SIZE+1) * (j*2+1));
		}
		for (int i = CHUNK_SIZE; i >= 0; i--) {
			terrainIndices.add(i + (CHUNK_SIZE+1) * (j*2+1));
			terrainIndices.add(i + (CHUNK_SIZE+1) * (j*2+2));
		}
	}
	
	// create index array for the ribbon
	int base = (CHUNK_SIZE+1) * (CHUNK_SIZE+1);
	for (int i = 0; i <= 4*CHUNK_SIZE; i++) {
		int side = (i / CHUNK_SIZE) % 4;
		int which (i % CHUNK_SIZE);
		
		// underground vertex
		ribbonIndices.add(base + which*4 + side);
		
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
		ribbonIndices.add(rx + (CHUNK_SIZE+1)*ry);
	}
	
	// create index array for the wireframe view of the terrain
	for (int j = 0; j <= CHUNK_SIZE; j++) {
		int start = (j & 1) ? CHUNK_SIZE : 0;
		int step = (j & 1) ? -1 : 1;
		int stop = (j & 1) ? -1 : (CHUNK_SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.add(i + (CHUNK_SIZE+1) * j);
	}
	for (int j = CHUNK_SIZE; j >= 0; j--) {
		int start = !(j & 1) ? CHUNK_SIZE : 0;
		int step = !(j & 1) ? -1 : 1;
		int stop = !(j & 1) ? -1 : (CHUNK_SIZE+1);
		for (int i = start; i != stop; i += step)
			wireframeIndices.add(j + (CHUNK_SIZE+1) * i);
	}
}


void ChunkData::addToVector(SimpleList<float> &vec, float x, float y, float z) {
	vec.add(x);
	vec.add(y);
	vec.add(z);
}

void ChunkData::addNormalToVector(SimpleList<float> &vec, int x, int y) {
	const float *pos = &normals[(y*(CHUNK_SIZE+1) + x) * 3];
	vec.add(pos[0]);
	vec.add(pos[1]);
	vec.add(pos[2]);
}
