#ifndef __TERRAIN_LIB_GEOMETRYCHUNK_H__
#define __TERRAIN_LIB_GEOMETRYCHUNK_H__

#include "TerrainLib/Config.h"
#include "TerrainLib/Chunk.h"
#include "TerrainLib/HeightMap.h"
#include "TerrainLib/SurfaceClassifier.h"
#include <vector>


namespace Terrain {

class GeometryChunk : public Chunk {
	public:
		static const int SIZE = 64;
	
		std::vector<float> vertices;
#ifdef TERRAIN_LIB_STORE_NORMALS_AS_BYTES
		std::vector<char> normals;
#else
		std::vector<float> normals;
#endif
		std::vector<unsigned char> surfaceIntensities;
		std::vector<unsigned short> terrainIndices;
		std::vector<unsigned short> ribbonIndices;
		std::vector<unsigned short> wireframeIndices;
		
		float ruggedness;
	
		GeometryChunk(const HeightMap *hm, const ChunkKey &k, int lUsed = 0, const SurfaceClassifier *sc = 0);
		virtual ~GeometryChunk() {};
	
	private:
		template <class T>
		inline static void addToVector(std::vector<T> &vec, T x, T y, T z) {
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
		
		inline void addNormal(const RlhUtil::Vec3 &normal) {
#ifdef TERRAIN_LIB_STORE_NORMALS_AS_BYTES
			addToVector(normals, (char) (127*normal.x), (char) (127*normal.y), (char) (127*normal.z));
#else
			addToVector(normals, normal.x, normal.y, normal.z);
#endif
		}
		
		template <class T>
		inline RlhUtil::Vec3t<T> getNormal(int index) const {
			index *= 3;
			RlhUtil::Vec3t<T> normal(normals[index + 0], normals[index + 1], normals[index + 2]);
#ifdef TERRAIN_LIB_STORE_NORMALS_AS_BYTES
			normal *= 1.0f / 127.f;
#endif
			return normal;
		}
		
		void computeNormalsFromVertices(float chunkSize);
		void getSurfaceIntensities(float x1, float y1, float chunkSize, const SurfaceClassifier *sc);
		void computeRuggedness();
};

}


#endif /* __TERRAIN_LIB_GEOMETRYCHUNK_H__ */

