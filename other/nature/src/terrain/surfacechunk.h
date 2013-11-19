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
	SurfaceChunk(const SimpleList<TerrainSurface*> &surfaces, const ChunkKey &k, int lUsed = 0);
	virtual ~SurfaceChunk();
	
	virtual int memorySize() const;
	
	static const unsigned int SIZE = 128;
	
	// contains one or more of these structs:
	struct Surface {
		Surface() {};
		inline Surface(TerrainSurface *s, Texture2D *i) : surface(s), intensityMap(i) {};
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
	int _memorySize;
	int _refCount;
	
#ifndef USE_SHADERS
	// all textures merged together
	Texture2D *_blendedTexture;
	void buildBlendedTexture();
#endif

public:
	inline int ref() { return ++_refCount; };
	inline int unref() { return --_refCount; };
	inline int refCount() { return _refCount; };
};


#endif /* __SURFACECHUNK_H__ */

