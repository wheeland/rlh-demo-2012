#ifndef __TERRAIN_LIB_SURFACE_QUALIFIER_H__
#define __TERRAIN_LIB_SURFACE_QUALIFIER_H__


namespace Terrain {


enum { SURFACE_COUNT = 4 };


class SurfaceClassifier {
	public:
		struct Intensities {
			float values[SURFACE_COUNT];
			
			Intensities() { 
				for (int i = 0; i < SURFACE_COUNT; i++) values[i] = 0.0f; 
			}
			
			float operator[](int n) {
				return (n >= 0 && n < SURFACE_COUNT) ? values[n] : 0.0f;
			}
		};
		
		virtual Intensities getIntensities(float x, float y, const float *height = 0, 
				const RlhUtil::Vec3* normal = 0) const = 0;
};


}


#endif /* __TERRAIN_LIB_SURFACE_QUALIFIER_H__ */

