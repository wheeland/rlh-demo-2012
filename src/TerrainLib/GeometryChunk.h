#ifndef __TERRAIN_LIB_GEOMETRYCHUNK_H__
#define __TERRAIN_LIB_GEOMETRYCHUNK_H__

#include "TerrainLib/Chunk.h"
#include "TerrainLib/HeightMap.h"
#include "TerrainLib/SurfaceClassifier.h"
#include <vector>


namespace Terrain {

class GeometryChunk : public Chunk {
	public:
		static const int SIZE = 64;
	
		std::vector<float> vertices;
		std::vector<float> normals;
		std::vector<unsigned char> surfaceIntensities;
		std::vector<unsigned short> terrainIndices;
		std::vector<unsigned short> ribbonIndices;
		std::vector<unsigned short> wireframeIndices;
	
		GeometryChunk(const HeightMap *hm, const ChunkKey &k, int lUsed = 0, const SurfaceClassifier *sc = 0);
		virtual ~GeometryChunk() {};
	
	private:
		static void addToVector(std::vector<float> &vec, float x, float y, float z) {
			vec.push_back(x);
			vec.push_back(y);
			vec.push_back(z);
		};
		
		template <class T>
		static void copyToVector(std::vector<T> &vec, int x, int y, int dataSize) {
			const T *pos = &vec[(y*(SIZE+1) + x) * dataSize];
			for (int i = 0; i < dataSize; i++)
				vec.push_back(pos[i]);
		}
		
		void computeNormalsFromVertices(float chunkSize);
		
		void getSurfaceIntensities(float x1, float y1, float chunkSize, const SurfaceClassifier *sc);
};

}


#endif /* __TERRAIN_LIB_GEOMETRYCHUNK_H__ */

