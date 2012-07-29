#ifndef __TERRAINSURFACE_H__
#define __TERRAINSURFACE_H__

#include <texture2d.h>
#include <global.h>
#include <color.h>
#include <containers/simplelist.h>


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
	
	const Texture &terrainTexture() const;
	const SimpleList<const Texture&> &detailTextures() const;
	
#ifndef USE_SHADERS
	const Color &baseColor() const;
#endif
	
	/*
	virtual void renderDetail();
	virtual float detailTHreshold();
	virtual Texture getIntensity(HeightMap *map);
	*/
protected:
	
	
};


#endif /* __TERRAINSURFACE_H__ */

