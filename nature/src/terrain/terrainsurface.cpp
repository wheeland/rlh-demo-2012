#include <terrain/terrainsurface.h>


TerrainSurface::TerrainSurface(Bitmap *intensityMap, Texture2D *groundTexture, float spacing)
	: _terrainTexture(groundTexture, spacing), _intensityMap(intensityMap)
{
#ifndef USE_SHADERS
	float r = 0;
	float g = 0;
	float b = 0;
	unsigned char *curr = groundTexture->bitmap()->pixels();
	int size = groundTexture->width() * groundTexture->height();
	for (int i = 0; i < size; i++) {
		r += *(curr++);
		g += *(curr++);
		b += *(curr++);
	}
	r /= size;
	g /= size;
	b /= size;
	_baseColor.set(r, g, b);
#endif
}


TerrainSurface::~TerrainSurface() {
}


Bitmap *TerrainSurface::intensityMap(const ChunkKey &key) const {
	
}

