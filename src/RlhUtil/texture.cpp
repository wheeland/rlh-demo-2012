#include "texture.h"
#include "RlhUtil/sdnoise1234.h"
#include "RlhUtil/mathutil.h"

#include <cstdio>


namespace RlhUtil {


static TextureManager *_instance = 0;

void TextureManager::setTextureManager(TextureManager *mgr) {
	if (!_instance)
		_instance = mgr;
}

TextureManager* TextureManager::instance() {
	return _instance;
}

Texture *TextureManager::generateNoiseTexture(unsigned int size, unsigned int components, float phases) {
	Bitmap *bitmap = new Bitmap(size, size, components);
	
	if (components > 4)
		components = 4;
	
	float PI2 = 3.141593f * 2.0f;
	float halfphase = phases / 2.0f;
	
	for (unsigned int i = 0; i < size; i++) {
		for (unsigned int j = 0; j < size; j++) {
			float s = i / (float) size;
			float t = j / (float) size;
			
			float nx = cos(s*PI2) * halfphase;
			float ny = cos(t*PI2) * halfphase;
			float nz = sin(s*PI2) * halfphase;
			float nw = sin(t*PI2) * halfphase;
			
			for (unsigned int k = 0; k < components; k++) {
				// modify coordinates, so color channels will have different noise
				if (k == 1) nx += 0.5f;
				if (k == 2) ny += 0.5f;
				if (k == 3) nz += 0.5f;
				
				float noise = MathUtil::clamp(0.5f * (1+sdnoise4(nx, ny, nz, nw, 0, 0, 0, 0)), 0.0f, 1.0f);
				bitmap->at(i, j, k) = (unsigned char) (noise*255);
			}
		}
	}
	
	char buf[128];
	sprintf(buf, "Noise (%dx%d, %g phases)", size, size, phases);

	Texture *result = createTexture(bitmap, 0, components, buf);
	result->setWrapMode(Texture::REPEAT);
	
	return result;
}

} // namespace
