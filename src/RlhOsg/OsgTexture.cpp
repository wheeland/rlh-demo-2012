#include "OsgTexture.h"

#include <cstring>
#include <osgDB/ReadFile>
#include <cstdio>


namespace RlhOsg {


OsgTexture::OsgTexture(std::string name, osg::Texture2D *tex)
	: Texture(name)
	, texture(tex)
{
}

		
void OsgTexture::setWrapMode(WrapMode mode) {
	osg::Texture::WrapMode osgMode;
	if (mode == CLAMP_TO_EDGE) osgMode = osg::Texture::CLAMP_TO_EDGE;
	if (mode == MIRROR) osgMode = osg::Texture::MIRROR;
	if (mode == REPEAT) osgMode = osg::Texture::REPEAT;
	
	texture->setWrap(osg::Texture::WRAP_S, osgMode);
	texture->setWrap(osg::Texture::WRAP_T, osgMode);
}


void OsgTexture::setMinFilter(FilterMode mode) {
//	osg::Texture::FilterMode osgMode;
//	switch (mode) {
//		case LINEAR: 
}


void OsgTexture::setMagFilter(FilterMode mode) {
}


RlhUtil::Texture *OsgTextureManager::createTexture(osg::Image *image, const std::string &name) {
	return new OsgTexture(name, new osg::Texture2D(image));
}


RlhUtil::Texture *OsgTextureManager::loadTexture(const std::string &path) {
	if (_loadedTextures.count(path) == 0) {
		RlhUtil::Texture *tex = createTexture(osgDB::readImageFile(path), path);
		if (tex == NULL) return NULL;
		_loadedTextures[path] = dynamic_cast<OsgTexture*>(tex);
		_loadedTextures[path]->setWrapMode(RlhUtil::Texture::REPEAT);
	}

	return _loadedTextures[path];
}


RlhUtil::Texture *OsgTextureManager::createTexture(
	const RlhUtil::Bitmap *bitmap, int firstComponent, int componentCount, const std::string &name
) {
	// check components 
	if (componentCount < 0) {
		componentCount = bitmap->bytesPerPixel() - firstComponent;
		if (componentCount > 4)
			componentCount = 4;
	}
	
	if (firstComponent < 0 || firstComponent + componentCount > bitmap->bytesPerPixel()) 
	{
		return NULL;
	}

	// determine pixel format
	GLenum pixelFormat;
	int destComponents = componentCount;
	switch (componentCount) {
		case 1:
			pixelFormat = GL_RED; 
			destComponents = 1;
			break;
		case 2: 
		case 3:
			pixelFormat = GL_RGB;
			destComponents = 3; 
			break;
		case 4:
			pixelFormat = GL_RGBA;
			destComponents = 4; 
			break;
		default:
			pixelFormat = GL_RED;
			destComponents = 1; 
	}
	
	osg::Image *img = new osg::Image();
	img->allocateImage(bitmap->width(), bitmap->height(), 1, pixelFormat, GL_UNSIGNED_BYTE);
	
	// copy data
	unsigned char *dest = (unsigned char *) img->data();
	unsigned char *src = (unsigned char *) bitmap->pixels();
	for (int i = 0; i < bitmap->height() * bitmap->width(); i++) {
		for (int k = 0; k < componentCount; k++)
			dest[k] = src[firstComponent + k];
		
		for (int k = componentCount; k < destComponents; k++)
			dest[k] = 0;
			
		dest += destComponents;
		src += bitmap->bytesPerPixel();
	}
	
	std::string actualName = name;
	
	if (actualName == "") {
		char buff[128];
		sprintf(buff, "Bitmap(%dx%d, %dbit)", bitmap->width(), bitmap->height(), bitmap->bytesPerPixel()*8);
		actualName = buff;
	}
	
	return createTexture(img, actualName);
}

}
