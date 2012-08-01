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
	delete _intensityMap;
}


Bitmap *TerrainSurface::intensityMap(const ChunkKey &key) const {
	int mapSize = _intensityMap->width();
	unsigned char *mapPixels = _intensityMap->pixels();
	
	// extens of the sub-map within the global intensity map
	int x1, y1, size;
	key.getAbsolutes(_intensityMap->width(), x1, y1, size);
	
	// texture size can be smaller than information space given by
	// global intensity map
	int texSize = (size <= 128) ? size : 128;
	int stride = size / texSize;
	
	// we now have (size+1)^2 values that we want to fit into texSize^2 bitmap
	// bytes. that means for almost all values we have to merge two values
	// together
	Bitmap *result = new Bitmap(texSize, texSize, 1);
	unsigned char *dest = result->pixels();
	float repTexSize = 1.0f / (texSize-1);
	
	// facX and facY will run from 0..1 through the loops.
	// they will control how much the left/right resp. upper/lower pixels
	// of the source map will affect the dest. pixel
	unsigned char *line = mapPixels + (y1 * mapSize);
	float facY = 0.0f;
	
	for (int j = 0; j < texSize; j++) {
		unsigned char *src = line + x1;
		float facX = 0.0f;
		
		for (int i = 0; i < texSize; i++) {
			*(dest++) = 
				(1-facX) * (1-facY) * src[0] +
				(1-facX) * facY     * src[stride * mapSize] + 
				facX     * (1-facY) * src[stride] +
				facX     * facY     * src[stride * (mapSize+1)];
			
			facX += repTexSize;
			src += stride;
		}
		
		facY += repTexSize;
		line += stride * mapSize;
	}
	
	return result;
}
