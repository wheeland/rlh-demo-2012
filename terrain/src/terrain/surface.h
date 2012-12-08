#ifndef __TERRAINSURFACE_H__
#define __TERRAINSURFACE_H__


namespace Terrain {
class Surface;
}


#include "chunk.h"
#include "texture.h"
#include "vec3.h"

#include <list>


namespace Terrain {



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
class Surface {
	public:
		// ground texture + scaling
		struct GroundTexture {
			inline GroundTexture() : texture(0) {};
			inline GroundTexture(Texture *t, float s) : texture(t), spacing(s) {};
			Texture *texture;
			float spacing;
		};
	
	protected:
		GroundTexture _terrainTexture;
		std::list<GroundTexture> _detailTextures;
		Bitmap *_intensityMap;
	
	public:
		// x,y range from 0..1
		struct IntensityMapCallback {
			virtual unsigned char operator()(float x, float y) const = 0;
		};
		
		// The given bitmap has to be 2^x+1 * 2^x+1 in size!
		Surface(Bitmap *intensityMap, Texture *groundTexture, float spacing);
		Surface(const IntensityMapCallback &cb, unsigned int intMapSize, Texture *groundTexture, float spacing);
		~Surface();
	
		// ground texture + details
		inline const GroundTexture &terrainTexture() const { return _terrainTexture; };
		inline const std::list<GroundTexture> &detailTextures() const { return _detailTextures; };
	
		Bitmap *intensityMap(const Chunk &key) const;
	
		/*
		virtual void renderDetail();
		virtual float detailTHreshold();
		*/
};

}

#endif /* __TERRAINSURFACE_H__ */
