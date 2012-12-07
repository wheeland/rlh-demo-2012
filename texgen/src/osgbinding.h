#ifndef __TEXGEN_OSGBINDING_H__
#define __TEXGEN_OSGBINDING_H__

#include "image.h"
#include <osgDB/WriteFile>
#include <cstdio>

namespace TexGen {

template <class Type, unsigned int Size>
osg::Image *toOsgImage(const ImageRGB<Type,Size> &image) {
	osg::Image *img = new osg::Image();
	img->setImage(Size, Size, 1, GL_RGB, GL_RGB, GL_UNSIGNED_BYTE, 
	              image.createData(), osg::Image::USE_NEW_DELETE);
	return img;
};

template <class Type, unsigned int Size>
void writeImage(const ImageRGB<Type,Size> &image, const std::string &path) {
	osg::ref_ptr<osg::Image> img = toOsgImage(image);
	osgDB::writeImageFile(*img, path);
};

template <class Type, unsigned int Size>
void printImage(const ImageRGB<Type,Size> &image) {
	unsigned char *data = image.createData();
	for (int i = 0; i < Size; i++) {
		for (int j = 0; j < Size; j++) {
			printf("(%3d,%3d,%3d) ", data[j*Size+i], data[j*Size+i+1], data[j*Size+i+2]);
		}
		printf("\n");
	}
};

}

#endif /* __TEXGEN_OSGBINDING_H__ */
