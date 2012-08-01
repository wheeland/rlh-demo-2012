#include "texture2d.h"


Texture2D::Texture2D(Bitmap *bm, bool deleteBitmap) {
	_bitmap = bm;
	w = _bitmap->width();
	h = _bitmap->height();
	bpp = _bitmap->bytesPerPixel();

	if (bpp == 1)
		type = GL_ALPHA;
	else if (bpp == 3)
		type = GL_RGB;
	else if (bpp == 4)
		type = GL_RGBA;
	
	glTexGenerated = false;
	ownBitmap = deleteBitmap;
}


Texture2D *Texture2D::fromFile(const char *path) {
	Bitmap *bm = Bitmap::fromFile(path);
	return bm ? new Texture2D(bm, true) : 0;
}


Texture2D::~Texture2D() {
	if (ownBitmap)
		delete _bitmap;
	if (glTexGenerated) {
		glDeleteTextures(1, &glTex);
	}
}


GLuint Texture2D::glTexture() {
	if (!glTexGenerated) {
		// generate openGL texture
		glGenTextures(1, &glTex);
		glBindTexture(GL_TEXTURE_2D, glTex);
	
		// use bilinear filtering
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	
		glTexImage2D(GL_TEXTURE_2D, 0, bpp, w, h, 0, type, GL_UNSIGNED_BYTE, _bitmap->pixels());
		
		glTexGenerated = true;
		
		if (ownBitmap) {
			delete _bitmap;
			_bitmap = 0;
		}
	}
	
	return glTex;
}

