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
		s.intensityMap = new Texture2D(surfaces[i]->getIntensityMap(key));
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
void SurfaceChunk::buildBlendedTexture() {
	int sCount = _surfaces.size();
	Bitmap *bm = new Bitmap(SIZE, SIZE, 3);
	
	// get surface base colors + intensity maps
	Color *surfaceColors = new Color[sCount];
	const unsigned char **intensities = new const unsigned char*[sCount];
	for (int i = 0; i < sCount; i++) {
		surfaceColors[i] = _surfaces[i].surface->baseColor();
		intensities[i] = _surfaces[i].intensityMap->bitmap()->pixels();
	}
	
	unsigned char *curr = bm->pixels();
	
	for (int i = 0; i < SIZE*SIZE; i++) {
		Color c;
		float total = 0.0f;
		
		for (int k = 0; k < sCount; k++) {
			unsigned char intensity = *(intensities[k]++);
			if (intensity > 0) {
				float fac = intensity/255.f;
				total += fac;
				c.red += surfaceColors[k].red * fac;
				c.green += surfaceColors[k].green * fac;
				c.blue += surfaceColors[k].blue * fac;
			}
		}
		
		c *= 1.0f / total;
		*(curr++) = (unsigned char) c.red;
		*(curr++) = (unsigned char) c.green;
		*(curr++) = (unsigned char) c.blue;
	}
	
	delete [] surfaceColors;
	delete [] intensities;
	
	_blendedTexture = new Texture2D(bm, true);
}


Texture2D *SurfaceChunk::blendedTexture() {
	if (_blendedTexture == 0)
		buildBlendedTexture();
	return _blendedTexture;
}
#endif
