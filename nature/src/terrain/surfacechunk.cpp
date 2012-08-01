#include <terrain/surfacechunk.h>



SurfaceChunk::SurfaceChunk(const SimpleList<TerrainSurface*> &surfaces, const ChunkKey &k)
	: Chunk(k), _surfaces(surfaces.size())
{
#ifndef USE_SHADERS
	_blendedTexture = 0;
#endif

	for (int i = 0; i < surfaces.size(); i++) {
		Surface s;
		s.surface = surfaces[i];
		s.intensityMap = new Texture2D(surfaces[i]->intensityMap(key));
		_surfaces.add(s);
	}
}


SurfaceChunk::~SurfaceChunk() {
#ifndef USE_SHADERS
	if (_blendedTexture)
		delete _blendedTexture;
#endif

	for (int i = 0; i < _surfaces.size(); i++) {
		delete _surfaces[i].intensityMap;
	}
}


#ifndef USE_SHADERS
struct SurfaceTrait {
	Color baseColor;
	const unsigned char *intensity;
	unsigned int intensitySize;
};

void SurfaceChunk::buildBlendedTexture() {
	int sCount = _surfaces.size();
	Bitmap *bm = new Bitmap(SIZE, SIZE, 3);
	
	// get surface base colors + intensity maps
	SurfaceTrait *traits = new SurfaceTrait[sCount];
	for (int i = 0; i < sCount; i++) {
		traits[i].baseColor = _surfaces[i].surface->baseColor();
		traits[i].intensity = _surfaces[i].intensityMap->bitmap()->pixels();
		traits[i].intensitySize = _surfaces[i].intensityMap->width();
	}
	
	unsigned char *curr = bm->pixels();
	
	for (int j = 0; j < SIZE; j++) {
		for (int i = 0; i < SIZE; i++) {
			Color c;
			float total = 0.0f;
		
			for (int k = 0; k < sCount; k++) {
				// calculate offset to intensity map
				unsigned int &intSize = traits[k].intensitySize;
				unsigned int intOffset = j*intSize + (i*intSize) / SIZE;
				unsigned char intensity = traits[k].intensity[intOffset];
				
				if (intensity > 0) {
					float fac = intensity/255.f;
					total += fac;
					c += traits[k].baseColor * fac;
				}
			}
		
			c *= 1.0f / total;
			*(curr++) = (unsigned char) c.red;
			*(curr++) = (unsigned char) c.green;
			*(curr++) = (unsigned char) c.blue;
		}
	}
	
	delete [] traits;
	
	_blendedTexture = new Texture2D(bm, true);
}


Texture2D *SurfaceChunk::blendedTexture() {
	if (_blendedTexture == 0)
		buildBlendedTexture();
	return _blendedTexture;
}
#endif
