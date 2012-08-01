#ifndef __TEXTURE_H__
#define __TEXTURE_H__


#include "bitmap.h"
#include <GL/gl.h>


class Texture2D {
protected:
	unsigned int w;
	unsigned int h;
	unsigned int bpp;
	int type;
	
	Bitmap *_bitmap;
	bool ownBitmap;
	
	GLuint glTex;
	bool glTexGenerated;

public:
	Texture2D(Bitmap *bm, bool deleteBitmap = false);
	static Texture2D *fromFile(const char *path);
	~Texture2D();
	
	inline unsigned int width() { return w; };
	inline unsigned int height() { return h; };
	inline unsigned int bytesPerPixel() { return bpp; };
	inline Bitmap *bitmap() { return _bitmap; };
	
	GLuint glTexture();
};


#endif /* __TEXTURE_H__ */

