#ifndef __COLOR_H__
#define __COLOR_H__

struct Color {
public:
	unsigned short red;
	unsigned short green;
	unsigned short blue;
	
	Color() : red(0), green(0), blue(0) {};
	Color(unsigned short r, unsigned short g, unsigned short b) : red(r), green(g), blue(b) {};
	
	Color& operator+=(const Color &other) {
		red += other.red;
		green += other.green;
		blue += other.blue;
		return *this;
	};
	
	void normalize() {
		unsigned short max = red;
		if (green > max)
			max = green;
		if (blue > max)
			max = blue;
		if (max > 255) {
			float fac = 255.f / max;
			red *= fac;
			green *= fac;
			blue *= fac;
		}
	};
};

#endif /* __COLOR_H__ */

