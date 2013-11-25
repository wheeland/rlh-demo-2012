#ifndef __TERRAIN_LIB_HeightMapRenderer_H__
#define __TERRAIN_LIB_HeightMapRenderer_H__


#include "TerrainLib/ChunkDB.h"
#include "TerrainLib/GeometryChunk.h"
#include "TerrainLib/RenderBackend.h"


namespace Terrain {

typedef ChunkDB<GeometryChunk> GeometryChunkDB;

/**
 * This class is responsible for building VBOs with vertex information and
 * building the quad-tree and sending it, using the RenderBackend, to the 
 * graphics card.
 */
class HeightMapRenderer {
	private:
		/**
		 * quadtree-structure to hold chunks of different levels that are
		 * currently needed
		 */
		class TerrainNode : public ChunkKey {
			private:
				HeightMapRenderer *renderer;
				TerrainNode *children[4];
			
				GeometryChunk *geometryChunk;
				RenderBackend::BufferedGeometry *bufferedGeom;
			
			public:
				TerrainNode(const ChunkKey &k, HeightMapRenderer *r);
				~TerrainNode();
			
				bool canRenderChildren();
				void destroyChildren();
				bool getChunks(bool waitForCompletion);
				
				friend class HeightMapRenderer;
		};
		
		void traverse(TerrainNode *node, RenderInfo *renderInfo);
		bool shouldRenderNodeChildren(TerrainNode *node, float size, float dist);
		void doRenderNode(TerrainNode *node);
		
		// base
		RenderBackend *backend;
		HeightMap *_heightMap;
		TerrainNode *rootNode;
		
		// Chunk databas
		GeometryChunkDB *_chunkDB;
		
		// options
		float _detailThreshold;
		int _lowestChunkSize;	// how far should the quadtree be split?
		bool _showWireframe;
		
		// textures to bind before rendering
		typedef std::map<std::string, RenderBackend::TextureList> GlobalTextureMap;
		GlobalTextureMap _globalTextures;
	
	public:
		HeightMapRenderer(
			HeightMap *heightMap, 
			GeometryChunkDB *chunkDB, 
			RenderBackend *rb
		);
		~HeightMapRenderer();
		
		inline float detailThreshold() const { return _detailThreshold; }
		
		void setDetailThreshold(float dt) { _detailThreshold = dt; };
		void setLowestChunkSize(float lcs) { _lowestChunkSize = lcs; };
		void setShowWireframe(bool wf) { backend->setShowWireframe(_showWireframe = wf); };
		
		void addGlobalTextures(const std::string &name, const RenderBackend::TextureList &textures);
		
		void createUniforms();
		void render();
};

}


#endif /* __TERRAIN_LIB_HeightMapRenderer_H__ */

