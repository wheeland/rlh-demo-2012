#include "surfacechunk.h"

#include <cstdio>


namespace Terrain {

SurfaceChunk::SurfaceChunk(const std::vector<Surface*> &surfaces, const ChunkKey &k, int lUsed)
	: Chunk(k, lUsed)
{
	for (int i = 0; i < surfaces.size(); i++) {
		// get intensity map for each surface. if the surface is not "active"
		// within the area, this may result in NULL
		Bitmap *intMap = surfaces[i]->intensityMap(k);
		
		if (intMap) {
			// create description name for intensity map
			std::string name = surfaces[i]->terrainTexture().texture->name();
			name += " intensity map for: ";
			name += keyToString();
			
			// create texture
			Texture *tex = TextureManager::instance()->createTexture(intMap, name);
			tex->wrapClampToEdge();
			delete intMap;
			_details.push_back(Detail(surfaces[i], tex));
		}
	}
}


SurfaceChunk::~SurfaceChunk() {
	for (int i = 0; i < _details.size(); i++) {
		delete _details[i].intensityMap;
	}
}

}
