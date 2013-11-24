#ifndef __TERRAIN_LIB_SURFACE_QUALIFIER_H__
#define __TERRAIN_LIB_SURFACE_QUALIFIER_H__


namespace Terrain {


enum { SURFACE_COUNT = 4 };


struct SurfaceIntensities {
	float values[SURFACE_COUNT];

	SurfaceIntensities()
	{ 
		for (int i = 0; i < SURFACE_COUNT; i++) values[i] = 0.0f; 
	}

	float operator[](int n)
	{
		return (n >= 0 && n < SURFACE_COUNT) ? values[n] : 0.0f;
	}
	
	void add(const SurfaceIntensities &other, float factor)
	{
		for (int i = 0; i < SURFACE_COUNT; i++) {
			values[i] += other.values[i] * factor;
		}
	}
	
	void normalize() 
	{
		float total = 0.0f;
		for (int i = 0; i < SURFACE_COUNT; i++)
			total += values[i];
		if (total > 0.0f)
			for (int i = 0; i < SURFACE_COUNT; i++)
				values[i] /= total;
	}
};


class SurfaceClassifier {
	public:
		virtual SurfaceIntensities getIntensities(float x, float y, const float *height = 0, 
				const RlhUtil::Vec3* normal = 0) const = 0;
};


}


#endif /* __TERRAIN_LIB_SURFACE_QUALIFIER_H__ */

