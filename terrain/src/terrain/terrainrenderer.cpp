#include "terrainrenderer.h"
#include "util/math.h"


			
namespace Terrain {


TerrainRenderer::TerrainNode::TerrainNode(const ChunkKey &k, Terrain *t)
	: ChunkKey(k), terrain(t), geometryChunk(NULL), bufferdGeom(NULL)
{
	getChunks(false);
	for (int i = 0; i < 4; i++) {
		children[i] = NULL;
	}
}

TerrainRenderer::TerrainNode::~TerrainNode() {
	if (geometryChunk != NULL) {
		geometryChunk->unref();
		terrain->getGeometryChunkDB()->release(geometryChunk);
	}
	destroyChildren();
}

bool TerrainRenderer::TerrainNode::getChunks(bool waitForCompletion) {
	if (geometryChunk == NULL) {
		geometryChunk = terrain->getGeometryChunkDB()->request(*this, waitForCompletion);

		if (geometryChunk != NULL)
			geometryChunk->ref();
	}
	
	return (geometryChunk != NULL);
}

bool TerrainRenderer::TerrainNode::canRenderChildren() {
	bool canRender = true;
	for (int i = 0; i < 4; i++) {
		if (children[i] == NULL)
			children[i] = new TerrainNode(childKey(i), terrain);
		
		if (!children[i]->getChunks(false)) {
			canRender = false;
		}
	}
	return canRender;
}

void TerrainRenderer::TerrainNode::destroyChildren() {
	for (int i = 0; i < 4; i++) {
		if (children[i]) {
			delete children[i];
			children[i] = NULL;
		}
	}
}



TerrainRenderer::TerrainRenderer(Terrain *t, RenderBackend *rb)
	: terrain(t)
	, backend(rb)
	, _detailThreshold(0.02f)
	, _lowestChunkSize(GeometryChunk::SIZE)
	, _showWireframe(false)
{
	rootNode = new TerrainNode(ChunkKey(), t);
	
}

TerrainRenderer::~TerrainRenderer() {
	delete rootNode;
}

void TerrainRenderer::traverse(TerrainRenderer::TerrainNode *node, RenderInfo *renderInfo) {
	// get position, extens of node
	float x, y, size;
	node->getAbsolutes(terrain->size(), x, y, size);
	
	// check distance from viewer to this node
	float nearx = MathUtil::fclamp(renderInfo->eye[0], x, x+size);
	float neary = MathUtil::fclamp(renderInfo->eye[1], y, y+size);
	float nearz = terrain->heightAt(nearx, neary);
	float dist = MathUtil::fdist(nearx, neary, nearz, renderInfo->eye[0], renderInfo->eye[1], renderInfo->eye[2]);
	
	// should node be rendered directly?
	float detail = size / (dist * GeometryChunk::SIZE);
	bool renderChildren = (size > _lowestChunkSize) && (detail > _detailThreshold);
	
	if (renderChildren && node->canRenderChildren()) {
		for (int i = 0; i < 4; i++)
			traverse(node->children[i], renderInfo);
		return;
	}
	
	// render this node
	if (node->getChunks(true)) {
		node->destroyChildren();
		doRenderNode(node);
	}
}

void TerrainRenderer::render() {
	terrain->checkFinishedJobs();
	
	backend->startRendering();
	
	backend->setUniform("terrainMinHeight", terrain->minHeight());
	backend->setUniform("terrainMaxHeight", terrain->maxHeight());
	backend->setUniform("chunkSize", GeometryChunk::SIZE);
	
	RenderInfo info = backend->getRenderInfo();
	traverse(rootNode, &info);
	
	backend->finishRendering();
}

void TerrainRenderer::doRenderNode(TerrainNode *node) {
	float x, y, size;
	
	node->getAbsolutes(terrain->size(), x, y, size);
	
	// set position/scale uniforms
	backend->setUniform("terrainVertexMultiplier", size / GeometryChunk::SIZE);
	backend->setUniform("terrainVertexOffset", x, y);
	
	// make sure geometry is buffered
	if (node->bufferdGeom == NULL)
		node->bufferdGeom = backend->createGeometryBuffer(node->geometryChunk);
	
	backend->render(node->bufferdGeom);
}


}
