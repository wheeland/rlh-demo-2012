#ifndef __BITMAP_H__
#define __BITMAP_H__


struct SDL_Surface;


class Bitmap {
protected:
	unsigned int w;
	unsigned int h;
	unsigned int bpp;
	unsigned char *data;

public:
	static Bitmap *fromFile(const char *path);
	Bitmap(const SDL_Surface &surface);
	Bitmap(int _w, int _h, int _bpp);
	~Bitmap();
	
	void saveToBmp(const char *path);
	
	inline unsigned int width() { return w; };
	inline unsigned int height() { return h; };
	inline unsigned int bytesPerPixel() { return bpp; };
	inline unsigned char *pixels() { return data; };
	unsigned int memorySize() { return w*h*bpp; };
};


#endif /* __BITMAP_H__ */

