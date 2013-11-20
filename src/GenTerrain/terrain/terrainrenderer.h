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
			TerrainRenderer *renderer;
			TerrainNode *children[4];
			
			GeometryChunk *geometryChunk;
			RenderBackend::BufferedGeometry *bufferedGeom;
			
			SurfaceChunk *surfaceChunk;
			
			TerrainNode(const ChunkKey &k, TerrainRenderer *r);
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
		
		// options
		float _detailThreshold;
		int _lowestChunkSize;	// how far should the quadtree be split?
		bool _showWireframe;
		
		// adjustment
		float _heightFactor;
		
		// noise texture
		Texture *noise2D;
		Texture *precipitation;
	
	public:
		TerrainRenderer(Terrain *t, RenderBackend *rb);
		~TerrainRenderer();
		
		void setDetailThreshold(float dt) { _detailThreshold = dt; };
		void setLowestChunkSize(float lcs) { _lowestChunkSize = lcs; };
		void setShowWireframe(bool wf) { backend->setShowWireframe(_showWireframe = wf); };
		
		float heightFactor() const { return _heightFactor; };
		float setHeightFactor(float h) { return (_heightFactor = h); };
		
		void createUniforms();
		void render();
};

}


#endif /* __TERRAINRENDERER_H__ */

