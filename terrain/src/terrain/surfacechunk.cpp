#include "surfacechunk.h"

#include <cstdio>


namespace Terrain {

SurfaceChunk::SurfaceChunk(const std::vector<Surface*> &surfaces, const ChunkKey &k, int lUsed)
	: Chunk(k, lUsed)
{
	for (unsigned int i = 0; i < surfaces.size(); i++) {
		// get intensity map for each surface. if the surface is not "active"
		// within the area, this may result in NULL
		Bitmap *intMap = surfaces[i]->intensityMap(k);
		
		if (intMap) {
			// create description name for intensity map
			std::string texName = surfaces[i]->terrainTexture().texture->name();
			std::string name = texName + " intensity map for: ";
			name += keyToString();
			
			
			// debug: save img to HD
//			std::string shortname = texName.substr(texName.find("/")+1);
//			shortname = shortname.substr(0, shortname.find("."));
//			char buf[4096];
//			sprintf(buf, "_%d_%d_%d.bmp", x(), y(), level());
//			intMap->saveToBmp(shortname + buf);
			
			// create texture
			Texture *tex = TextureManager::instance()->createTexture(intMap, name);
			tex->setWrapMode(Texture::CLAMP_TO_EDGE);
			delete intMap;
			_details.push_back(Detail(surfaces[i], tex));
		}
	}
}


SurfaceChunk::~SurfaceChunk() {
	for (unsigned int i = 0; i < _details.size(); i++) {
		delete _details[i].intensityMap;
	}
}

}
