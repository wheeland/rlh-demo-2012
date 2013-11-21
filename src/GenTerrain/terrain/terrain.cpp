#include "terrain.h"
#include "RlhUtil/workerthread.h"
#include "RlhUtil/mathutil.h"
#include "RlhUtil/array2d.h"
#include "RlhUtil/sdnoise1234.h"

#include <cmath>
#include <cstring>
#include <cstdlib>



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

		sand = MathUtil::clamp((4.0-5.0*height), 0.0, 1.0) * MathUtil::clamp(1.3-4*(1-steep), 0.0, 1.0);
		grass = MathUtil::clamp(1.1-2.5*(1-steep), 0.0, 1.0)
				* MathUtil::clamp(1.0 - ((height-0.45)*(height-0.45)*8), 0.0, 1.0);
		vegetation = (grass > 0.5) ? (grass*steep*steep) : 0.0;
	
		snow = MathUtil::clamp((relHeight-0.8)*8*steep*steep*steep, 0.0, 1.0);
	};
};


//
// Create map that tells how humid each coordinate on the island is.
// do this by tracing rain-clouds from the ocean across the island.
// they lose water and may get stuck at mountains. assume steady west-wind.
//
void Terrain::buildPrecipitationMap(unsigned int size, float loss, float waterHeight, float cloudBlockHeight) {
	if (_precipitationMap)
		return;
	
	_precipitationMap = new Bitmap(size, size, 1);
	float *rainFront = new float[size];
	float *swapArray = new float[size];
	
	float scaleFac = totalSize() / size;
	float revloss = loss / size;
	
	for (unsigned int i = 0; i < size; i++) rainFront[i] = 1.0f;
	
	// move clouds east
	for (unsigned int i = 0; i < size; i++) {
		// advance clouds
		for (unsigned int j = 0; j < size; j++) {
			// fill map with current values
			_precipitationMap->at(i, j) = 255*rainFront[j];
			
			float height = heightMap->heightAt(i*scaleFac, j*scaleFac);
			
			// if we are over water, recharge
			if (height < waterHeight) {
				swapArray[j] = 1.0f;
			}
			else {
				unsigned int upper = (j > 0) ? (j-1) : 0;
				unsigned int lower = (j < size-1) ? (j+1) : (size-1);
				
				// adjust to neighboring humidity
				float aimVal = MathUtil::max(rainFront[j], rainFront[upper], rainFront[lower]);
				swapArray[j] = (aimVal + rainFront[j]) / 2.0f;
				
				// calculate loss
				float loss = revloss;
				if (height > cloudBlockHeight) {
					float relheight = (height - cloudBlockHeight) / (heightMap->maxHeight() - cloudBlockHeight);
					loss *= relheight * 5.0f;
				}
				swapArray[j] = MathUtil::clamp(swapArray[j] - loss, 0.0f, 1.0f);
			}
		}
		
		std::swap(rainFront, swapArray);
	}
	
	for (unsigned int i = 0; i < size; i++) rainFront[i] = 1.0f;
	
	// from the west comes humidity too, albeit only for short distances
	for (int i = size-1; i >= 0; i--) {
		// advance clouds
		for (unsigned int j = 0; j < size; j++) {
			// fill map with current values
			unsigned char val = 255*rainFront[j];
			if (val > _precipitationMap->at(i, j))
				_precipitationMap->at(i, j) = val;
			
			// if we are over water, recharge
			if (heightMap->heightAt(i*scaleFac, j*scaleFac) < waterHeight) {
				swapArray[j] = 1.0f;
			}
			else {
				unsigned int upper = (j > 0) ? (j-1) : 0;
				unsigned int lower = (j < size-1) ? (j+1) : (size-1);
				
				// adjust to neighboring humidity
				float aimVal = MathUtil::max(rainFront[j], rainFront[upper], rainFront[lower]);
				swapArray[j] = (aimVal + rainFront[j]) / 2.0f;
				swapArray[j] = MathUtil::clamp(rainFront[j] - revloss*4.0f, 0.0f, 1.0f);
			}
		}
		
		std::swap(rainFront, swapArray);
	}
	
	delete rainFront;
	delete swapArray;
}


Terrain::Terrain(HeightMap *hm, float texScale)
	:	heightMap(hm)
	,	_precipitationMap(0)
{
	_geometryChunkDB = new ChunkDB<GeometryChunk>(this, generateGeometryChunk, &chunkJobsToDo);
	_surfaceChunkDB = new ChunkDB<SurfaceChunk>(this, generateSurfaceChunk, &chunkJobsToDo, 2);
	
	// create worker thread to process chunk requests in ChunkDB's
	workerThreads.push_back(new RlhUtil::WorkerThread(chunkJobsToDo, chunkJobsDone));
	
	// create Tiles
	RlhUtil::Array2D<Tile> tiles(1024, 1024);
	for (unsigned int i = 0; i < tiles.s(); i++) {
		for (unsigned int j = 0; j < tiles.t(); j++) {
			Vec3 normal;
			float x = (i / (float) tiles.s()) * totalSize();
			float y = (j / (float) tiles.t()) * totalSize();
			float rh = (hm->heightAt(x, y, &normal)-hm->minHeight()) / (hm->maxHeight()-hm->minHeight());
			tiles.at(i,j).compute(rh, normal);
		}
	}
	
	buildPrecipitationMap(128, 1.2, hm->relHeight(0.05f), hm->relHeight(0.75f));
	
	// test: create new surfaces
	#define SURFACE_COUNT 4
	const char *texNames[SURFACE_COUNT] = {"grass.jpg", "rock.jpg", "snow.jpg", "sand.jpg"};
	const float texScales[SURFACE_COUNT] = {0.5f, 1.0f, 1.5f, 2.0f};
	Texture *tex[SURFACE_COUNT];
	Bitmap *intMap[SURFACE_COUNT];
	for (unsigned int i = 0; i < SURFACE_COUNT; i++) {
		tex[i] = TextureManager::instance()->loadTexture(std::string("data/GenTerrain/") + texNames[i]);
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
	return new GeometryChunk(t->heightMap, key);
}


SurfaceChunk *Terrain::generateSurfaceChunk(const Terrain *t, const ChunkKey &key) {
	return new SurfaceChunk(t->_surfaces, key);
}


void Terrain::checkFinishedJobs() {
	RlhUtil::Job *job;
	
	while (chunkJobsDone.tryGet(job))
		job->done();
}

struct ConstErosionParameters : public HeightMap::ErosionParameters {
	private:
		float kr, ks, ke, kc;
	public:
		ConstErosionParameters(float r, float s, float e, float c)
			: kr(r), ks(s), ke(e), kc(c)
		{};
		
		virtual float getRain(float x, float y) const { return kr; };
		virtual float getSolubility(float x, float y) const { return ks; };
		virtual float getEvaporation(float x, float y) const { return ke; };
		virtual float getSedimentCapacity(float x, float y) const { return kc; };
};

void Terrain::erode(int count) {
	ConstErosionParameters params(0.01, 0.01, 0.5, 0.01);
	heightMap->erode(params, count);
}

}

