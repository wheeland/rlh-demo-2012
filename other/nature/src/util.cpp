#include "util.h"

#include <cmath>


GLuint generateTexture(SDL_Surface *image) {
	GLuint result;
	
	/* check what pixel format we got */
	int type = GL_RGB;
	if (image->format->BytesPerPixel == 3 && image->format->Rmask > image->format->Bmask)
		type = 0x80e0;
	if (image->format->BytesPerPixel == 4) {
		if (image->format->Rmask > image->format->Bmask)
			type = 0x80e1;
		else
			type = GL_RGBA;
	}
	
	/* so we have loaded the image file correctly, now transform it into texture */
	glGenTextures(1, &result);
	glBindTexture(GL_TEXTURE_2D, result);
	
	/* use bilinear filtering */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, image->format->BytesPerPixel, image->w, image->h, 
					0, type, GL_UNSIGNED_BYTE, image->pixels);
	
	return result;
}



float fbound(float min, float x, float max) {
	if (min > x)
		return min;
	if (max < x)
		return max;
	return x;
}


float fdist(float x1, float y1, float x2, float y2) {
	float dx = x2-x1;
	float dy = y2-y1;
	return sqrt(dx*dx + dy*dy);
}
