#ifndef __UTIL_H__
#define __UTIL_H__

#ifdef WIN32
#include <windows.h>
#endif

#include <GL/glew.h>
#include <GL/gl.h>
#include <SDL/SDL.h>


GLuint generateTexture(SDL_Surface *image);
float fbound(float min, float x, float max);
float fdist(float x1, float y1, float x2, float y2);


#endif /* __UTIL_H__ */

