#include "surface.h"
#include "TerrainUtil/mathutil.h"


namespace Terrain {


Surface::Surface(Bitmap *intensityMap, Texture *groundTexture, float spacing)
	: _terrainTexture(groundTexture, spacing), _intensityMap(intensityMap)
{
}


Surface::Surface(const Surface::IntensityMapCallback &cb, unsigned int intMapSize, Texture *groundTexture, float spacing)
	: _terrainTexture(groundTexture, spacing)
{
	if (!MathUtil::isPowerOf2(intMapSize)) {
		unsigned int newSize = 1;
		while (newSize < intMapSize) newSize *= 2;
		intMapSize = newSize;
	}
	
	_intensityMap = new Bitmap(intMapSize, intMapSize, 1);
	for (unsigned int i = 0; i < intMapSize; i++) {
		for (unsigned int j = 0; j < intMapSize; j++) {
			_intensityMap->at(i, j) = cb(i / (float) intMapSize, j / (float) intMapSize);
		}
	}
}


Surface::~Surface() {
	delete _intensityMap;
	delete _terrainTexture.texture;
}


Bitmap *Surface::intensityMap(const Chunk &key) const {
	unsigned int mapSize = _intensityMap->width();
	unsigned char *mapPixels = _intensityMap->pixels();
	
	// extens of the sub-map within the global intensity map
	unsigned int x1, y1, size;
	key.getAbsolutes(_intensityMap->width(), x1, y1, size);
	
	// texture size can be smaller than information space given by
	// global intensity map
	unsigned int texSize = (size <= 256) ? size : 256;
	unsigned int stride = size / texSize;
	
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
	
	for (unsigned int j = 0; j < texSize; j++) {
		unsigned char *src = line + x1;
		float facX = 0.0f;
		
		for (unsigned int i = 0; i < texSize; i++) {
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

}
