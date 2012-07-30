#ifndef __DETAILTEXTURECHUNK_H__
#define __DETAILTEXTURECHUNK_H__


#include <global.h>
#include <texture2d.h>
#include <containers/list.h>
#include <terrain/terrain.h>
#include <terrain/terrainsurface.h>


class DetailTextureChunk {
public:
	DetailTextureChunk(List<TerrainSurface> surfaces, int _x, int _y, int _level);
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
	
	const List<Surface> &surfaces() { return _surfaces; };
	
#ifndef USE_SHADERS
	// all textures merged together
	Texture2D *blendedTexture();
#endif

protected:
	List<Surface> _surfaces;
	
#ifndef USE_SHADERS
	// all textures merged together
	Texture2D *_blendedTexture;
	void buildBlendedTexture();
#endif
};


#endif /* __DETAILTEXTURECHUNK_H__ */

