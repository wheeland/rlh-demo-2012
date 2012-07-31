#ifndef __TERRAINSURFACE_H__
#define __TERRAINSURFACE_H__


class TerrainSurface;


#include <global.h>
#include <texture2d.h>
#include <color.h>
#include <containers/list.h>
#include <terrain/chunkmapping.h>



/**
 * This class represents a ground surface that can be used for the terrain,
 * e.g. grass, water, rock, ice, etc.
 * These surfaces may define detailed rendering techniques, which are used
 * below a specific threshold. That could be grass waving in the wind, or
 * waves or whatever.
 */
class TerrainSurface {
public:
	// ground texture + scaling
	struct Texture {
		Texture2D *texture;
		double spacing;
	};
	
	// ground texture + details
	const Texture &terrainTexture() const;
	const List<Texture> &detailTextures() const;
	
	Bitmap *getIntensityMap(const ChunkKey &key) const { return 0; }; // TODO
	
#ifndef USE_SHADERS
	const Color &baseColor() const { return Color(); }; // TODO
#endif
	
	/*
	virtual void renderDetail();
	virtual float detailTHreshold();
	*/
protected:
	
	
};


#endif /* __TERRAINSURFACE_H__ */

