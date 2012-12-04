#ifndef __GEOMETRYCHUNK_H__
#define __GEOMETRYCHUNK_H__


namespace Terrain {
	class Terrain;
	class GeometryChunk;
};


#include "chunk.h"
#include <vector>


namespace Terrain {

class GeometryChunk : public Chunk {
	public:
		static const int SIZE = 64;
	
		std::vector<float> vertices;
		std::vector<float> normals;
		std::vector<unsigned short> terrainIndices;
		std::vector<unsigned short> ribbonIndices;
		std::vector<unsigned short> wireframeIndices;
	
		GeometryChunk(const Terrain *terrain, const ChunkKey &k, int lUsed = 0, float scale = 1.0f);
		virtual ~GeometryChunk() {};
	
	private:
		static void addToVector(std::vector<float> &vec, float x, float y, float z) {
			vec.push_back(x);
			vec.push_back(y);
			vec.push_back(z);
		};
	
		void addNormalToVector(std::vector<float> &vec, int x, int y) {
			const float *pos = &normals[(y*(SIZE+1) + x) * 3];
			addToVector(vec, pos[0], pos[1], pos[2]);
		};
};

};


#endif /* __GEOMETRYCHUNK_H__ */

