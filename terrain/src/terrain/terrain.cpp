#include "terrain.h"
#include "util/workerthread.h"
#include "util/math.h"

#include <cmath>
#include <cstring>
#include <cstdlib>


namespace Terrain {


struct TerrainCallback : public Surface::IntensityMapCallback {
	private:
		Terrain *terrain;

	protected:
		Vec3 getNormal(float x, float y) const {
			return terrain->getNormalAt(x*terrain->size(), y*terrain->size());
		};

		float getRelHeight(float x, float y) const {
			return (terrain->heightAt(x*terrain->size(), y*terrain->size()) - terrain->minHeight())
					/ (terrain->maxHeight() - terrain->minHeight());
		};
		
		TerrainCallback(Terrain *t) : terrain(t) {};
};
				

struct GrassIntensityCallback : public TerrainCallback {
	public:
		GrassIntensityCallback(Terrain *t) : TerrainCallback(t) {};
		virtual unsigned char operator()(float x, float y) const {
			float rh = getRelHeight(x, y);
			Vec3 normal = getNormal(x, y);
			float heightFac = 0.1 + MathUtil::fclamp(0.8 - 1.6*fabs(0.5-rh), 0.0, 0.8);
			heightFac *= normal.z * normal.z * normal.z;
			return heightFac*255;
		};
};

struct RockIntensityCallback : public TerrainCallback {
	public:
		RockIntensityCallback(Terrain *t) : TerrainCallback(t) {};
		virtual unsigned char operator()(float x, float y) const {
			return 128;
		};
};
		


Terrain::Terrain(HeightMap *hm)
	:	heightMap(hm)
	,	chunkJobsToDo(new JobQueue())
	,	chunkJobsDone(new JobQueue())
{
	_geometryChunkDB = new ChunkDB<GeometryChunk>(this, generateGeometryChunk, chunkJobsToDo);
	_surfaceChunkDB = new ChunkDB<SurfaceChunk>(this, generateSurfaceChunk, chunkJobsToDo, 2);
	
	// create worker thread to process chunk requests in ChunkDB's
	workerThreads.push_back(new WorkerThread(*chunkJobsToDo, *chunkJobsDone));
	
	// test: create new surfaces
	Texture *tex1 = TextureManager::instance()->loadTexture("data/grass.jpg");
	Texture *tex2 = TextureManager::instance()->loadTexture("data/rock.jpg");
	tex1->wrapRepeat();
	tex2->wrapRepeat();
	_surfaces.push_back(new Surface(GrassIntensityCallback(this), 1024, tex1, 128));
	_surfaces.push_back(new Surface(RockIntensityCallback(this), 1024, tex2, 32));
}


GeometryChunk *Terrain::generateGeometryChunk(const Terrain *t, const ChunkKey &key) {
	return new GeometryChunk(t, key);
}


SurfaceChunk *Terrain::generateSurfaceChunk(const Terrain *t, const ChunkKey &key) {
	return new SurfaceChunk(t->_surfaces, key);
}


float Terrain::heightAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix > size() || iy > size())
		return minHeight();

	return heightMap->at(ix, iy);
}


Vec3 Terrain::getNormalAt(float x, float y) const {
	int ix = (int) x;
	int iy = (int) y;
	
	if (ix < 0 || iy < 0 || ix > size() || iy > size()) {
		return Vec3(0, 0, 1);
	} else {
		return heightMap->getNormalAt(ix, iy);
	}
}


void Terrain::checkFinishedJobs() {
	Job *job;
	
	while (chunkJobsDone->tryGet(job))
		job->done();
}

}

