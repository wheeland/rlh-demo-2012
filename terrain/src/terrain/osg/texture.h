#ifndef __TERRAIN_OSG_TEXTURE_H__
#define __TERRAIN_OSG_TEXTURE_H__


#include "../texture.h"
#include <osg/Texture2D>


namespace Terrain {

class OsgTexture : public Texture {
	protected:
		OsgTexture(std::string name, osg::Texture2D *tex);
		friend class OsgTextureManager;
		
	public:
		virtual ~OsgTexture() {};
	
		osg::ref_ptr<osg::Texture2D> texture;

		virtual void setWrapMode(WrapMode mode);
		virtual void setMinFilter(FilterMode mode);
		virtual void setMagFilter(FilterMode mode);		
};


class OsgTextureManager : public TextureManager{
	public:
		virtual Texture *loadTexture(const std::string &path);
		virtual Texture *createTexture(const Bitmap *bitmap, const std::string &name = "");
		Texture *createTexture(osg::Image *image, const std::string &name);
};

}

#endif /* __TERRAIN_OSG_TEXTURE_H__ */

