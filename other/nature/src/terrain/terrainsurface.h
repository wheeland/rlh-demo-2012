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
 *
 * Detail textures are textures that are laid on top of the actual texture
 * to create a good looking surface even when viewed from greater distance.
 */
class TerrainSurface {
public:
	// ground texture + scaling
	struct Texture {
		inline Texture(Texture2D *t, float s) : texture(t), spacing(s) {};
		Texture2D *texture;
		float spacing;
	};
	
protected:
	Texture _terrainTexture;
	PtrList<Texture> _detailTextures;
	Bitmap *_intensityMap;

	
public:
	// The given bitmap has to be 2^x+1 * 2^x+1 in size!
	TerrainSurface(Bitmap *intensityMap, Texture2D *groundTexture, float spacing);
	~TerrainSurface();
	
	// ground texture + details
	inline const Texture &terrainTexture() const { return _terrainTexture; };
	inline const PtrList<Texture> &detailTextures() const { return _detailTextures; };
	
	Bitmap *intensityMap(const ChunkKey &key) const;
	
#ifndef USE_SHADERS
protected:
	Color _baseColor;
public:
	inline const Color &baseColor() const { return _baseColor; };
#endif
	
	/*
	virtual void renderDetail();
	virtual float detailTHreshold();
	*/
};


#endif /* __TERRAINSURFACE_H__ */

