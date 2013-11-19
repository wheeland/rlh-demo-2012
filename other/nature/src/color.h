#ifndef __COLOR_H__
#define __COLOR_H__

struct Color {
public:
	unsigned int red;
	unsigned int green;
	unsigned int blue;
	
	Color() : red(0), green(0), blue(0) {};
	Color(unsigned int r, unsigned int g, unsigned int b) : red(r), green(g), blue(b) {};
	
	Color& operator+=(const Color &other) {
		return addColor(other);
	};
	
	Color &operator*=(float fac) {
		red *= fac;
		green *= fac;
		blue *= fac;
		return *this;
	};
	
	Color operator*(float fac) {
		Color c;
		c *= fac;
		return c;
	};
	
	Color &addColor(const Color &other, int fac = 1) {
		red += other.red * fac;
		green += other.green * fac;
		blue += other.blue * fac;
		return *this;
	};
	
	void set(unsigned char r, unsigned char g, unsigned char b) {
		red = r;
		green = g;
		blue = b;
	};
	
	void normalize() {
		unsigned int max = red;
		if (green > max)
			max = green;
		if (blue > max)
			max = blue;
		if (max > 255) {
			*this *= 255.f / max;
		}
	};
};

#endif /* __COLOR_H__ */

