#ifndef __TERRAINRENDERER_H__
#define __TERRAINRENDERER_H__


#include "chunk.h"
#include "terrain.h"
#include "renderbackend.h"


namespace Terrain {

class TerrainRenderer {
	private:
		// quadtree-structure to hold chunks of different levels that are
		// currently needed
		struct TerrainNode : public ChunkKey {
			Terrain *terrain;
			TerrainNode *children[4];
			
			GeometryChunk *geometryChunk;
			RenderBackend::BufferedGeometry *bufferedGeom;
			
			SurfaceChunk *surfaceChunk;
			
			TerrainNode(const ChunkKey &k, Terrain *t);
			~TerrainNode();
			
			bool canRenderChildren();
			void destroyChildren();
			bool getChunks(bool waitForCompletion);
		};
		
		void traverse(TerrainNode *node, RenderInfo *renderInfo);
		void doRenderNode(TerrainNode *node);
		
		Terrain *terrain;
		TerrainNode *rootNode;
		
		RenderBackend *backend;
		bool createdTextureUniformArrays;
		
		// options
		float _detailThreshold;
		int _lowestChunkSize;	// how far should the quadtree be split?
		bool _showWireframe;
	
	public:
		TerrainRenderer(Terrain *t, RenderBackend *rb);
		~TerrainRenderer();
		
		void setDetailThreshold(float dt) { _detailThreshold = dt; };
		void setLowestChunkSize(float lcs) { _lowestChunkSize = lcs; };
		void setShowWireframe(bool wf) { backend->setShowWireframe(_showWireframe = wf); };
		
		void render();
};

}


#endif /* __TERRAINRENDERER_H__ */

