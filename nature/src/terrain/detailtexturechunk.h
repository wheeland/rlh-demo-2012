#ifndef __DETAILTEXTURECHUNK_H__
#define __DETAILTEXTURECHUNK_H__


class DetailTextureChunk;


#include <global.h>
#include <texture2d.h>
#include <containers/simplelist.h>
#include <terrain/terrain.h>
#include <terrain/terrainsurface.h>


class DetailTextureChunk {
public:
	DetailTextureChunk(const SimpleList<TerrainSurface*> &surfaces, int _x, int _y, int _level);
	~DetailTextureChunk();
	
	static const unsigned int SIZE = 128;
	
	int x;
	int y;
	int level;
	
	// contains one or more of these structs:
	struct Surface {
		TerrainSurface *surface;
		Texture2D *intensityMap;
	};
	
	const SimpleList<Surface> &surfaces() { return _surfaces; };
	
#ifndef USE_SHADERS
	// all textures merged together
	Texture2D *blendedTexture();
#endif

protected:
	SimpleList<Surface> _surfaces;
	
#ifndef USE_SHADERS
	// all textures merged together
	Texture2D *_blendedTexture;
	void buildBlendedTexture();
#endif
};


#endif /* __DETAILTEXTURECHUNK_H__ */

