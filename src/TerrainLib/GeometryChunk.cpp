#include "GeometryChunk.h"
#include "RlhUtil/mathutil.h"
#include "RlhUtil/array2d.h"

#include <cmath>
#include <cfloat>
#include <SDL/SDL.h>


namespace Terrain {


void GeometryChunk::computeNormalsFromVertices(float chunkSize)
{
	// create height-grid from vertex data
	RlhUtil::Array2D<float> heights(SIZE+1, SIZE+1);
	int offset = 0;
	for (int j = 0; j <= SIZE; j++) {
		for (int i = 0; i <= SIZE; i++) {
			heights(i, j) = vertices[offset + 2];
			offset += 3;
		}
	}
	
	// create grid of interpolated triangle normals between vertices
	RlhUtil::Array2D<RlhUtil::Vec3> avgSquareNormals(SIZE, SIZE);
	float tileSize = chunkSize / SIZE;
	
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			float h00 = heights(i, j);
			float h01 = heights(i, j+1);
			float h10 = heights(i+1, j);
			float h11 = heights(i+1, j+1);
			RlhUtil::Vec3 right(tileSize, 0, h10-h00);
			RlhUtil::Vec3 up(0, tileSize, h01-h00);
			RlhUtil::Vec3 normal1 = right ^ up;
			normal1.normalize();
			
			RlhUtil::Vec3 left(-tileSize, 0, h01-h11);
			RlhUtil::Vec3 down(0, -tileSize, h10-h11);
			RlhUtil::Vec3 normal2 = left ^ down;
			normal2.normalize();
			
			RlhUtil::Vec3 normal = (normal1 + normal2);
			normal.normalize();
			avgSquareNormals(i, j) = normal;
		}
	}
	
	normals.clear();
	
	// calculate per-vertex normals
	offset = 0;
	for (int j = 0; j <= SIZE; j++) {
		for (int i = 0; i <= SIZE; i++) {
			RlhUtil::Vec3 normal(0, 0, 0);
			
			for (int k = 0; k < 4; k++) {
				int x = i - (k%2);
				int y = j - (k/2);
				if (x >= 0 && y >= 0 && x < SIZE && y < SIZE)
					normal += avgSquareNormals(x, y);
			}
			
			normal.normalize();
			
			// write into normals array
			addNormal(normal);
		}
	}
}	


void GeometryChunk::getSurfaceIntensities(float x1, float y1, float chunkSize, const SurfaceClassifier *sc)
{
	float tileSize = chunkSize / SIZE;
	int offset = 0;
	
	for (int j = 0; j <= SIZE; j++) {
		for (int i = 0; i <= SIZE; i++) {
			float posX = x1 + (float)i * tileSize;
			float posY = y1 + (float)j * tileSize;
			
			// get height and normal
			float height = vertices[3 * offset + 2];
			RlhUtil::Vec3 normal = getNormal<float>(offset);
			offset++;
			
			// get surface intensities
			SurfaceIntensities ints;
			if (sc) ints = sc->getIntensities(posX, posY, &height, &normal);
			for (int surf = 0; surf < SURFACE_COUNT; surf++) {
				surfaceIntensities.push_back(MathUtil::clamp(255.f * ints[surf], 0.f, 255.f));
			}
		}
	}
}


void GeometryChunk::computeRuggedness()
{
	RlhUtil::Vec3d normalSum;
	std::vector<RlhUtil::Vec3d> allNormals;
	
	// gather all normals, find mean
	for (int i = 0; i < (SIZE+1)*(SIZE+1); i ++) {
		RlhUtil::Vec3d normal = getNormal<double>(i);
		normalSum += normal;
		allNormals.push_back(normal);
	}
	
	normalSum.normalize();
	
	// stddev
	float variance = 0.0f;
	for (int i = 0; i < allNormals.size(); i++) {
		float diff = 1.0 - fabs(allNormals[i] * normalSum);
		variance += pow(diff, 8.0f);
	}
	variance /= allNormals.size();
	
	ruggedness = pow(variance, 1.0f / 8.0f);
}


GeometryChunk::GeometryChunk(const HeightMap *hm, const ChunkKey &k, int lUsed, const SurfaceClassifier *sc)
	: Chunk(k, lUsed)
{
	int startTime = SDL_GetTicks();
	
	// reserve enough space
	vertices.reserve((SIZE+1) * (SIZE+5) * 3);
	normals.reserve((SIZE+1) * (SIZE+5) * 3);
	surfaceIntensities.reserve((SIZE+1) * (SIZE+5) * SURFACE_COUNT);
	
	terrainIndices.reserve((SIZE+1) * SIZE * 2);
	ribbonIndices.reserve(8*SIZE + 2);
	wireframeIndices.reserve((SIZE+1) * (SIZE+1) * 2);
	
	// get sizes
	float x1, y1, totalSize;
	getAbsolutes((float) hm->size(), x1, y1, totalSize);
	float horscale = totalSize / (float)SIZE;
	
	// create terrain vertices
	float lowest = FLT_MAX;			// lowest terrain height
	float highest = -FLT_MAX;		// highest terrain height
	RlhUtil::Vec3 normal;
	bool haveNormals = hm->computesNormalEfficiently();
	
	for (int j = 0; j <= SIZE; j++) {
		for (int i = 0; i <= SIZE; i++) {
			float posX = x1 + (float)i * horscale;
			float posY = y1 + (float)j * horscale;
			
			float height = hm->heightAt(posX, posY, haveNormals ? &normal : 0);
			if (lowest > height)
				lowest = height;
			if (highest < height)
				highest = height;
			addToVector<float>(vertices, i, j, height);
			
			// only if the normals are already available, add it to vector
			if (haveNormals) {
				addNormal(normal);
			}
		}
	}
	
	int timeVertexCreate = SDL_GetTicks() - startTime;
	
	// create normals ourself?
	if (!haveNormals) {
		computeNormalsFromVertices(totalSize);
	}
	
	int timeNormalsCompute = SDL_GetTicks() - startTime - timeVertexCreate;
	
	getSurfaceIntensities(x1, y1, totalSize, sc);
	
	// create ribbon vertices
	float lowHeight = lowest - (highest-lowest) / 8.0f;
	for (int i = 0; i <= SIZE; i++) {
		addToVector<float>(vertices, i, 0, lowHeight);
		addToVector<float>(vertices, SIZE, i, lowHeight);
		addToVector<float>(vertices, SIZE-i, SIZE, lowHeight);
		addToVector<float>(vertices, 0, SIZE-i, lowHeight);
		
		// copy normals and surface intensities
		copyToVector(normals, i, 0, 3);
		copyToVector(normals, SIZE, i, 3);
		copyToVector(normals, SIZE-i, SIZE, 3);
		copyToVector(normals, 0, SIZE-i, 3);
		
		copyToVector(surfaceIntensities, i, 0, SURFACE_COUNT);
		copyToVector(surfaceIntensities, SIZE, i, SURFACE_COUNT);
		copyToVector(surfaceIntensities, SIZE-i, SIZE, SURFACE_COUNT);
		copyToVector(surfaceIntensities, 0, SIZE-i, SURFACE_COUNT);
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
	
	int timeStuff = SDL_GetTicks() - startTime - timeVertexCreate - timeNormalsCompute;
	
	computeRuggedness();
	
	int timeRuggedness = SDL_GetTicks() - startTime - timeVertexCreate - timeNormalsCompute - timeStuff;
	int timeTotal = SDL_GetTicks() - startTime;
}


}
