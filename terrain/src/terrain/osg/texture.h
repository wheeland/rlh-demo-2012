#ifndef __TERRAIN_OSG_TEXTURE_H__
#define __TERRAIN_OSG_TEXTURE_H__


#include "../texture.h"
#include <osg/Texture2D>


namespace Terrain {

class OsgTexture : public Texture {
	private:
		void setWrap(osg::Texture::WrapMode mode);
	public:
		osg::ref_ptr<osg::Texture2D> texture;
		virtual void wrapClampToEdge() { setWrap(osg::Texture::CLAMP_TO_EDGE); };
		virtual void wrapMirror() { setWrap(osg::Texture::MIRROR); };
		virtual void wrapRepeat() { setWrap(osg::Texture::REPEAT); };
};


class OsgTextureManager : public TextureManager{
	public:
		virtual Texture *loadTexture(const std::string &path);
		virtual Texture *createTexture(const Bitmap *bitmap);
		Texture *createTexture(osg::Image *image);
};

}

#endif /* __TERRAIN_OSG_TEXTURE_H__ */

