#ifndef __TERRAINSURFACE_H__
#define __TERRAINSURFACE_H__

#include <texture2d.h>


class TerrainSurface {
public:
	// ground texture + scaling
	struct Texture {
		Texture2D *texture;
		double spacing;
	}
	
	const Texture &terrainTexture() const;
	std::list<const Texture&> detailTextures() const;
	
protected:
	
	
};


#endif /* __TERRAINSURFACE_H__ */

