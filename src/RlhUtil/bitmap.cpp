#include "bitmap.h"
#include "mathutil.h"

#include <cstring>
#include <SDL/SDL_image.h>


namespace RlhUtil {


Bitmap *Bitmap::fromFile(const char *path) {
	SDL_Surface *image = IMG_Load(path);
	if (!image)
		return 0;
	
	Bitmap *bm = new Bitmap(*image);
	SDL_FreeSurface(image);
	
	return bm;
}


Bitmap::Bitmap(int _w, int _h, int _bpp) {
	w = _w;
	h = _h;
	bpp = _bpp;
	data = new unsigned char[w*h*bpp];
	mapMinValue = 0.0f;
	mapMaxValue = 0.0f;
}


Bitmap::Bitmap(const SDL_Surface &surface) {
	w = surface.w;
	h = surface.h;
	bpp = surface.format->BytesPerPixel;
	data = new unsigned char[w*h*bpp];
	
	// copy data TODO: check for scanline
	if (bpp == 4)
		memcpy(data, surface.pixels, w*h*bpp);
	else if (bpp == 3 && surface.format->Rmask < surface.format->Bmask) // RGB
		memcpy(data, surface.pixels, w*h*bpp);
	else if (bpp == 3 && surface.format->Rmask > surface.format->Bmask) { // BGR
		unsigned char *line = (unsigned char*) surface.pixels;
		unsigned char *dest = data;
		for (unsigned int j = 0; j < h; j++) {
			for (unsigned int x = 0; x < w; x++) {
				unsigned char *px = &line[x*3];
				dest[0] = px[2];
				dest[1] = px[1];
				dest[2] = px[0];
				dest += 3;
			}
			line += surface.pitch;
		}
	}
}


void Bitmap::saveToBmp(const std::string &path) const {
	unsigned char *useData = data;
	
	if (bpp == 1) {
		int wh = w*h;
		useData = new unsigned char[wh*3];
		unsigned char *src = data;
		unsigned char *dest = useData;
		for (int i = 0; i < wh; i++) {
			dest[0] = dest[1] = dest[2] = *src;
			dest += 3;
			src++;
		}
	}
	
	SDL_Surface *s = SDL_CreateRGBSurfaceFrom(useData, w, h, 24, 3*w, 0xFF, 0xFF00, 0xFF0000, 0);
	SDL_SaveBMP(s, path.c_str());
	SDL_FreeSurface(s);
	
	if (bpp == 1)
		delete [] useData;
}


Bitmap::~Bitmap() {
	delete data;
}


void Bitmap::setMinMaxValues(float min, float max)
{
	mapMinValue = min;
	mapMaxValue = max;
}


float Bitmap::floatValueAt(int x, int y, int component) const
{
	x = MathUtil::clamp(x, 0, (int)width()-1);
	y = MathUtil::clamp(y, 0, (int)height()-1);
	return mapMinValue + (mapMaxValue - mapMinValue) * at(x, y);
}


float Bitmap::floatValueAtRelative(float rx, float ry, int component) const
{
	return floatValueAt(rx * width(), ry * height());
}

} //namespace
