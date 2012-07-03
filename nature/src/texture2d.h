#ifndef __TEXTURE_H__
#define __TEXTURE_H__


#include "bitmap.h"

#include <string>
#include <GL/gl.h>


class Texture2D {
protected:
	unsigned int w;
	unsigned int h;
	unsigned int bpp;
	int type;
	
	Bitmap *bitmap;
	bool ownBitmap;
	
	GLuint glTex;
	bool glTexGenerated;

public:
	Texture2D(Bitmap *bm, bool deleteBitmap = false);
	
	inline unsigned int width() { return w; };
	inline unsigned int height() { return h; };
	inline unsigned int bytesPerPixel() { return bpp; };
	
	GLuint glTexture();
};


#endif /* __TEXTURE_H__ */

