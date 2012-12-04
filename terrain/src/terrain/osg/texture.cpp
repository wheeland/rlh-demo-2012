#include "texture.h"

#include <cstring>
#include <osgDB/ReadFile>


namespace Terrain {

	
void OsgTexture::setWrap(osg::Texture::WrapMode wrap) {
	texture->setWrap(osg::Texture::WRAP_S, wrap);
	texture->setWrap(osg::Texture::WRAP_T, wrap);
}


Texture *OsgTextureManager::createTexture(osg::Image *image) {
	OsgTexture *tex = new OsgTexture();
	tex->texture = new osg::Texture2D(image);
	return tex;
}


Texture *OsgTextureManager::loadTexture(const std::string &path) {
	return createTexture(osgDB::readImageFile(path));
}


Texture *OsgTextureManager::createTexture(const Bitmap *bitmap) {
	GLenum pixelFormat;
	
	switch (bitmap->bytesPerPixel()) {
		case 1: pixelFormat = GL_RED; break;
		case 2: pixelFormat = GL_RG; break;
		case 3: pixelFormat = GL_RGB; break;
		case 4: pixelFormat = GL_RGBA; break;
		default: pixelFormat = GL_RED;
	}
	
	osg::Image *img = new osg::Image();
	img->allocateImage(bitmap->width(), bitmap->height(), 1, pixelFormat, GL_UNSIGNED_BYTE);
	memcpy(img->data(), bitmap->pixels(), bitmap->memorySize());
	
	return createTexture(img);
}


}
