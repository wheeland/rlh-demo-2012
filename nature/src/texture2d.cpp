#include "texture2d.h"


Texture2D::Texture2D(Bitmap *bm, bool deleteBitmap) {
	w = bitmap->width();
	h = bitmap->height();
	bpp = bitmap->bytesPerPixel();
	bitmap = bm;

	if (bpp == 1)
		type = GL_ALPHA;
	else if (bpp == 3)
		type = GL_RGB;
	else if (bpp == 4)
		type = GL_RGBA;
	
	glTexGenerated = false;
	ownBitmap = deleteBitmap;
}


Texture2D::~Texture2D() {
	if (ownBitmap)
		delete bitmap;
}


GLuint Texture2D::glTexture() {
	if (!glTexGenerated) {
		// generate openGL texture
		glGenTextures(1, &glTex);
		glBindTexture(GL_TEXTURE_2D, glTex);
	
		// use bilinear filtering
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	
		glTexImage2D(GL_TEXTURE_2D, 0, bpp, w, h, 0, type, GL_UNSIGNED_BYTE, bitmap->pixels());
		
		glTexGenerated = true;
		
		if (ownBitmap) {
			delete bitmap;
			bitmap = 0;
		}
	}
	
	return glTex;
}

