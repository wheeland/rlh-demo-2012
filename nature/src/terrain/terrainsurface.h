#ifndef __TERRAINSURFACE_H__
#define __TERRAINSURFACE_H__

#include <texture2d.h>


class TerrainSurface {
public:
	/* textures that are laid on top of top of the actual texture, 
	 * by multiplying the texture value by the detail texture. */
	struct Texture {
		Texture2D *texture;
		double spacing;
	}
	
	Texture *terrainTexture();
	std::list<Texture*> detailTextures();
	
	
protected:
	
	
};


#endif /* __TERRAINSURFACE_H__ */

