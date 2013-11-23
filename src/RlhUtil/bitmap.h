#ifndef __RLH_UTIL_BITMAP_H__
#define __RLH_UTIL_BITMAP_H__


#include <string>

struct SDL_Surface;


namespace RlhUtil {


class Bitmap {
	protected:
		unsigned int w;
		unsigned int h;
		unsigned int bpp;
		unsigned char *data;
		float mapMinValue;
		float mapMaxValue;

	public:
		static Bitmap *fromFile(const char *path);
		Bitmap(const SDL_Surface &surface);
		Bitmap(int _w, int _h, int _bpp);
		~Bitmap();
	
		void saveToBmp(const std::string &path) const;
	
		inline unsigned int width() const { return w; };
		inline unsigned int height() const { return h; };
		inline unsigned int bytesPerPixel() const { return bpp; };
		inline unsigned int memorySize() const { return w*h*bpp; };
		
		inline unsigned char const *pixels() const { return data; };
		inline unsigned char *pixels() { return data; };
		
		inline unsigned char &at(int x, int y, int component = 0) {
			return data[(x + w*y) * bpp + component];
		}
		inline unsigned char at(int x, int y, int component = 0) const {
			return data[(x + w*y) * bpp + component];
		}
		
		// float access
		inline float minValue() const { return mapMinValue; }
		inline float maxValue() const { return mapMaxValue; }
		void setMinMaxValues(float min, float max);
		
		float floatValueAt(int x, int y, int component = 0) const;
		float floatValueAtRelative(float rx, float ry, int component = 0) const;
		
};


} // namespace

#endif /* __RLH_UTIL_BITMAP_H__ */

