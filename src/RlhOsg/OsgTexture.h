#ifndef __RLH_OSG_TEXTURE_H__
#define __RLH_OSG_TEXTURE_H__


#include "RlhUtil/texture.h"
#include <osg/Texture2D>
#include <map>


namespace RlhOsg {


class OsgTexture : public RlhUtil::Texture {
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


class OsgTextureManager : public RlhUtil::TextureManager{
	public:
		virtual RlhUtil::Texture *loadTexture(const std::string &path);
		virtual RlhUtil::Texture *createTexture(
			const RlhUtil::Bitmap *bitmap, int firstComponent = 0, int componentCount = -1,
			const std::string &name = ""
		);
		RlhUtil::Texture *createTexture(osg::Image *image, const std::string &name);
	
	private:
		std::map<std::string, OsgTexture*> _loadedTextures;
};


}

#endif /* __RLH_OSG_TEXTURE_H__ */

