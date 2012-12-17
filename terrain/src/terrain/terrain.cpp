#include "terrain.h"
#include "util/workerthread.h"
#include "util/math.h"
#include "util/array2d.h"
#include "util/sdnoise1234.h"

#include <cmath>
#include <cstring>
#include <cstdlib>


using MathUtil::fclamp;


namespace Terrain {


struct Tile {
	float height;
	float steep;
	float sand;
	float grass;
	float vegetation;
	float snow;
	
	void compute(float relHeight, const Vec3& normal) {
		height = relHeight;
		steep = normal.z;

		sand = fclamp((4.0-5.0*height), 0, 1) * fclamp(1.3-4*(1-steep), 0, 1);
		grass = fclamp(1.1-2.5*(1-steep), 0, 1)
				* fclamp(1.0 - ((height-0.45)*(height-0.45)*8), 0, 1);
		vegetation = (grass > 0.5) ? (grass*steep*steep) : 0.0;
	
		snow = fclamp((relHeight-0.8)*8*steep*steep*steep, 0, 1);
	};
};


Terrain::Terrain(HeightMap *hm, float texScale)
	:	heightMap(hm)
{
	_geometryChunkDB = new ChunkDB<GeometryChunk>(this, generateGeometryChunk, &chunkJobsToDo);
	_surfaceChunkDB = new ChunkDB<SurfaceChunk>(this, generateSurfaceChunk, &chunkJobsToDo, 2);
	
	// create worker thread to process chunk requests in ChunkDB's
	workerThreads.push_back(new WorkerThread(chunkJobsToDo, chunkJobsDone));
	
	// create Tiles
	Array2D<Tile> tiles(1024, 1024);
	for (unsigned int i = 0; i < tiles.s(); i++) {
		for (unsigned int j = 0; j < tiles.t(); j++) {
			float x = (i / (float) tiles.s()) * size();
			float y = (j / (float) tiles.t()) * size();
			float rh = (heightAt(x,y)-minHeight()) / (maxHeight()-minHeight());
			tiles.at(i,j).compute(rh, normalAt(x,y));
		}
	}
	
	// test: create new surfaces
	#define SURFACE_COUNT 4
	const char *texNames[SURFACE_COUNT] = {"grass.jpg", "rock.jpg", "snow.jpg", "sand.jpg"};
	const float texScales[SURFACE_COUNT] = {0.5f, 1.0f, 1.5f, 2.0f};
	Texture *tex[SURFACE_COUNT];
	Bitmap *intMap[SURFACE_COUNT];
	for (unsigned int i = 0; i < SURFACE_COUNT; i++) {
		tex[i] = TextureManager::instance()->loadTexture(std::string("data/") + texNames[i]);
		tex[i]->setWrapMode(Texture::REPEAT);
		intMap[i] = new Bitmap(1024,1024,1);
	}
	for (unsigned int i = 0; i < 1024; i++) {
		for (unsigned int j = 0; j < 1024; j++) {
			float sand = tiles.at(i,j).sand;
			float grass = tiles.at(i,j).grass;
			float snow = tiles.at(i,j).snow;
			
			intMap[0]->at(i,j) = grass * 255;
			intMap[1]->at(i,j) = (1-snow) * (1-grass) * 120;
			intMap[2]->at(i,j) = snow * 255;
			intMap[3]->at(i,j) = (1-grass) * sand * 200;
		}
	}
	for (unsigned int i = 0; i < SURFACE_COUNT; i++)
		_surfaces.push_back(new Surface(intMap[i], tex[i], 16 * texScale * texScales[i]));
}


Terrain::~Terrain() {
//	printf("~Terrain(%p)\n", this);
	
	// tell worker threads to stop
	for (unsigned int i = 0; i < workerThreads.size(); i++) {
		workerThreads[i]->terminate();
	}
	
	// kill worker threads
	for (unsigned int i = 0; i < workerThreads.size(); i++) {
		workerThreads[i]->waitFor();
		delete workerThreads[i];
	}
	
	// delete surfaces
	for (unsigned int i = 0; i < _surfaces.size(); i++) {
		delete _surfaces[i];
	}
	
	delete _geometryChunkDB;
	delete _surfaceChunkDB;
	delete heightMap;
}


GeometryChunk *Terrain::generateGeometryChunk(const Terrain *t, const ChunkKey &key) {
	return new GeometryChunk(t, key);
}


SurfaceChunk *Terrain::generateSurfaceChunk(const Terrain *t, const ChunkKey &key) {
	return new SurfaceChunk(t->_surfaces, key);
}


static const float NOISE_FAC = 0.08f;


static void getInterpolationFactors(float t, float *facs) {
    float t2 = t * t;
    float t3 = t2 * t;
    float tmin = 1.0f - t;
    
    facs[0] = tmin*tmin*tmin / 6.0f;
    facs[1] = (3.0f*t3 - 6.0f*t2 + 4.0f) / 6.0f;
    facs[2] = (3.0f*(-t3 + t2 + t) + 1.0f) / 6.0f;
    facs[3] = t3 / 6.0f;
}


float Terrain::heightAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size() || iy >= size())
		return minHeight();
	
	float tx = x-ix;
	float ty = y-iy;
	
	// interpolate between 4 values - use bezier-curves.
	// interpolate across x first, then among the interpolated values
	float height = 0.0f, yHeight;
	float facx[4], facy[4];
	
	getInterpolationFactors(tx, facx);
	getInterpolationFactors(ty, facy);
	
	for (int i = 0; i < 4; i++) {
		yHeight = 0.0f;
		for (int j = 0; j < 4; j++)
			yHeight += heightMap->at(ix+i-1, iy+j-1) * facy[j];
		height += yHeight * facx[i];
	}
	
	// add noise
	height += NOISE_FAC * (sdnoise2(x, y, 0, 0) - 0.5f);
	
	return height;
}


Vec3 Terrain::normalAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size() || iy >= size())
		return Vec3(0, 0, 1);

	// interpolate between 4 values
	float dx1 = x - ix;
	float dy1 = y - iy;
	float dx2 = 1.0 - dx1;
	float dy2 = 1.0 - dy1;
	Vec3 interpolated = (dx2 * dy2 * heightMap->normalAt(ix, iy)
	                   + dx1 * dy2 * heightMap->normalAt(ix+1, iy)
	                   + dx1 * dy1 * heightMap->normalAt(ix+1, iy+1)
	                   + dx2 * dy1 * heightMap->normalAt(ix, iy+1));
	
	// make normal have z==1
	interpolated *= 1.0f / interpolated.z;
	
	// calc noise normal
	float nx, ny;
	sdnoise2(x, y, &nx, &ny);
	nx *= NOISE_FAC;
	ny *= NOISE_FAC;
	
	Vec3 result(interpolated.x - nx, interpolated.y - ny, 1.0f);
	result.normalize();
	
	return result;
}


float Terrain::heightAndNormalAt(float x, float y, Vec3 &normal) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix >= size() || iy >= size()) {
		normal = Vec3(0, 0, 1);
		return minHeight();
	}
	
	float tx = x-ix;
	float ty = y-iy;
	
	// interpolate between 16 height values - use bezier-curves.
	// interpolate across x first, then among the interpolated values
	float height = 0.0f, yHeight;
	float facx[4], facy[4];
	
	getInterpolationFactors(tx, facx);
	getInterpolationFactors(ty, facy);
	
	for (int i = 0; i < 4; i++) {
		yHeight = 0.0f;
		for (int j = 0; j < 4; j++)
			yHeight += heightMap->at(ix+i-1, iy+j-1) * facy[j];
		height += yHeight * facx[i];
	}
	
	// interpolate between 4 normal values
	float tx2 = 1.0 - tx;
	float ty2 = 1.0 - ty;
	Vec3 interpolated = (tx2 * ty2 * heightMap->normalAt(ix, iy)
	                   + tx  * ty2 * heightMap->normalAt(ix+1, iy)
	                   + tx  * ty  * heightMap->normalAt(ix+1, iy+1)
	                   + tx2 * ty  * heightMap->normalAt(ix, iy+1));
	
	// make normal have z==1
	interpolated *= 1.0f / interpolated.z;
	
	// calc noise normal
	float heightNoise, nx, ny;
	heightNoise = sdnoise2(x, y, &nx, &ny);
	nx *= NOISE_FAC;
	ny *= NOISE_FAC;
	
	normal = Vec3(interpolated.x - nx, interpolated.y - ny, 1.0f);
	normal.normalize();
	
	// add noise to height
	height += NOISE_FAC * (heightNoise - 0.5f);
	
	return height;
}


void Terrain::checkFinishedJobs() {
	Job *job;
	
	while (chunkJobsDone.tryGet(job))
		job->done();
}

}

