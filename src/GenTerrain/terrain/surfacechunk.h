#ifndef __SURFACECHUNK_H__
#define __SURFACECHUNK_H__


namespace Terrain {
class SurfaceChunk;
}


#include "surface.h"
#include "renderbackend.h"

#include <vector>


namespace Terrain {

class SurfaceChunk : public Chunk {
	public:
		SurfaceChunk(const std::vector<Surface*> &surfaces, const ChunkKey &k, int lUsed = 0);
		virtual ~SurfaceChunk();
	
		static const unsigned int SIZE = 128;
	
		// contains one or more of these structs:
		struct Detail {
			Detail() {};
			inline Detail(Surface *s, Texture *i) : surface(s), intensityMap(i) {};
			Surface *surface;
			Texture *intensityMap;
		};
	
		const std::vector<Detail> &details() const { return _details; };
	
	protected:
		std::vector<Detail> _details;
};

}

#endif /* __SURFACECHUNK_H__ */

