#include <terrain/surfacechunk.h>



SurfaceChunk::SurfaceChunk(const SimpleList<TerrainSurface*> &surfaces, const ChunkKey &k)
	: Chunk(k), _surfaces(surfaces.size())
{
	for (int i = 0; i < surfaces.size(); i++) {
		Surface s;
		s.surface = surfaces[i];
		s.intensityMap = new Texture2D(surfaces[i]->intensityMap(key));
		_surfaces.add(s);
	}
	
#ifndef USE_SHADERS
	_blendedTexture = 0;
	buildBlendedTexture();
#endif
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
	unsigned int cachedLineOffset;
	unsigned int cachedIntensity;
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
		for (int k = 0; k < sCount; k++) {
			unsigned int &intSize = traits[k].intensitySize;
			traits[k].cachedLineOffset = ((j*intSize) / SIZE) * intSize;
		}
		
		for (int i = 0; i < SIZE; i++) {
			Color c;
			int total = 0;
			int largestIntensity = 0;
			int largestIndex;
			
			// gather all intensities and check if one is dominant
			for (int k = 0; k < sCount; k++) {
				// calculate offset to intensity map
				unsigned int intOffset = traits[k].cachedLineOffset
				                          + (i*traits[k].intensitySize) / SIZE;
				
				int intensity = traits[k].intensity[intOffset];
				if (intensity > largestIntensity) {
					largestIntensity = intensity;
					largestIndex = k;
				}
				total += intensity;
				
				traits[k].cachedIntensity = intensity;
			}
			
			float largestFac = largestIntensity / total;

			if (largestFac > 0.7f) {
				largestFac -= 0.7f;
				largestFac *= 10;
				int gain = traits[largestIndex].cachedIntensity * largestFac;
				traits[largestIndex].cachedIntensity += gain;
				total += gain;
			}
			
			for (int k = 0; k < sCount; k++) {
				if (traits[k].cachedIntensity == 0)
					continue;
					
				c.addColor(traits[k].baseColor, traits[k].cachedIntensity);
			}

			c *= (1.0f / total);
			*(curr++) = (unsigned char) c.red;
			*(curr++) = (unsigned char) c.green;
			*(curr++) = (unsigned char) c.blue;
			
		}
	}
	
	delete [] traits;
/*	
	char buff[128];
	sprintf(buff, "blended_%d_%d_%d.bmp", key.level, key.x, key.y);
	bm->saveToBmp(buff);
*/
	_blendedTexture = new Texture2D(bm, true);
}


Texture2D *SurfaceChunk::blendedTexture() {
	if (_blendedTexture == 0)
		buildBlendedTexture();
	return _blendedTexture;
}
#endif
