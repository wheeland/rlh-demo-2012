#ifndef __TEXTURE_H__
#define __TEXTURE_H__


#include "bitmap.h"

#ifdef WIN32
#include <windows.h>
#endif

#include <GL/glew.h>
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

	GLuint minFilter;
	GLuint magFilter;
	GLuint wrap;

	int textureUnit;

public:
	Texture2D(Bitmap *bm, bool deleteBitmap = false);
	static Texture2D *fromFile(const char *path);
	~Texture2D();
	
	inline unsigned int width() { return w; };
	inline unsigned int height() { return h; };
	inline unsigned int bytesPerPixel() { return bpp; };
	inline Bitmap *bitmap() { return _bitmap; };

	inline void setMinMagFilter(GLuint _min, GLuint _mag) {
		minFilter = _min;
		magFilter = _mag;
	};
	inline void setWrap(GLuint mode) { wrap = mode; };
	
	GLuint glTexture();
	int bind();
	void unbind();

	static void unbindTextures();
};


#endif /* __TEXTURE_H__ */

