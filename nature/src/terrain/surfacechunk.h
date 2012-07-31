#ifndef __SURFACECHUNK_H__
#define __SURFACECHUNK_H__


class SurfaceChunk;


#include <global.h>
#include <texture2d.h>
#include <containers/simplelist.h>
#include <terrain/terrain.h>
#include <terrain/terrainsurface.h>


class SurfaceChunk : public Chunk {
public:
	SurfaceChunk(const SimpleList<TerrainSurface*> &surfaces, const ChunkKey &k);
	virtual ~SurfaceChunk();
	
	static const unsigned int SIZE = 128;
	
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


#endif /* __SURFACECHUNK_H__ */

