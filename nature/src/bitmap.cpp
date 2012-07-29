#include "bitmap.h"

#include <cstring>
#include <SDL/SDL_image.h>


Bitmap *Bitmap::fromFile(std::string path) {
	SDL_Surface *image = IMG_Load(path.c_str());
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
		for (int j = 0; j < h; j++) {
			for (int x = 0; x < w; x++) {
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


Bitmap::~Bitmap() {
	delete data;
}

