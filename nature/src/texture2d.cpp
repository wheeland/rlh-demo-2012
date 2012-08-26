#include "texture2d.h"

#include <cstring>
#include <cstdlib>


Texture2D::Texture2D(Bitmap *bm, bool deleteBitmap)
	: _bitmap(bm), w(bm->width()), h(bm->height()), bpp(bm->bytesPerPixel()),
	  glTexGenerated(false), ownBitmap(deleteBitmap),
	  minFilter(GL_LINEAR), magFilter(GL_LINEAR), wrap(GL_REPEAT),
	  textureUnit(-1)
{

	if (bpp == 1)
		type = GL_RED;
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
	
		glTexImage2D(GL_TEXTURE_2D, 0, bpp, w, h, 0, type, GL_UNSIGNED_BYTE, _bitmap->pixels());
	
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
		
		glTexGenerated = true;
		
		if (ownBitmap) {
			delete _bitmap;
			_bitmap = 0;
		}
	}
	
	return glTex;
}


static Texture2D **boundTextures = 0;
static unsigned int *boundTimestamps = 0;
static GLint maxTextureUnits = 0;
static unsigned int currentTimestamp = 0;


void Texture2D::unbind() {
	if (textureUnit >= 0) {
		glActiveTexture(GL_TEXTURE0 + textureUnit);
		glBindTexture(GL_TEXTURE_2D, 0);

		boundTextures[textureUnit] = 0;
		textureUnit = -1;
	}
}


int Texture2D::bind() {
	unsigned int lruStamp = 1 << 31;
	int lruIndex;
	
	// make sure static arrays are allocated
	if (!boundTextures) {
		glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
		boundTextures = (Texture2D**) calloc(maxTextureUnits, sizeof(Texture2D*));
		boundTimestamps = (unsigned int*) calloc(maxTextureUnits, sizeof(unsigned int));
	}

	// check if already bound - just activate texture unit and return
	if (textureUnit >= 0) {
		glActiveTexture(GL_TEXTURE0 + textureUnit);
		glEnable(GL_TEXTURE_2D);
		boundTimestamps[textureUnit] = currentTimestamp++;
		return textureUnit;
	}

	// find free texture unit
	for (int i = 0; i < maxTextureUnits; i++) {
		if (!boundTextures[i]) {
			textureUnit = i;
			goto bindThis;
		}
	}

	// find LRU texture
	for (int i = 0; i < maxTextureUnits; i++) {
		if (boundTimestamps[i] < lruStamp) {
			lruStamp = boundTimestamps[i];
			lruIndex = i;
		}
	}

	// unbind old texture, bind this
	textureUnit = lruIndex;
	boundTextures[textureUnit]->unbind();

bindThis:
	boundTextures[textureUnit] = this;
	boundTimestamps[textureUnit] = currentTimestamp++;

	glActiveTexture(GL_TEXTURE0 + textureUnit);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, glTexture());

	return textureUnit;
}


void Texture2D::unbindTextures() {
	if (!boundTextures)
		return;

	for (int i = 0; i < maxTextureUnits; i++) {
		if (boundTextures[i])
			boundTextures[i]->unbind();
	}
}
