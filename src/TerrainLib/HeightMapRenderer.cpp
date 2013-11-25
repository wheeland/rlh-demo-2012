#include "HeightMapRenderer.h"
#include "RlhUtil/mathutil.h"


			
namespace Terrain {


HeightMapRenderer::TerrainNode::TerrainNode(const ChunkKey &k, HeightMapRenderer *r)
	: ChunkKey(k), renderer(r), geometryChunk(NULL), bufferedGeom(NULL)
{
	getChunks(false);
	for (int i = 0; i < 4; i++) {
		children[i] = NULL;
	}
}

HeightMapRenderer::TerrainNode::~TerrainNode() {
	if (geometryChunk != NULL) {
		if (renderer->_chunkDB) {
			geometryChunk->unref();
			renderer->_chunkDB->release(geometryChunk);
		}
	}
	
	destroyChildren();
}

bool HeightMapRenderer::TerrainNode::getChunks(bool waitForCompletion) {
	if (geometryChunk == NULL) {
		geometryChunk = renderer->_chunkDB->request(*this, waitForCompletion);

		if (geometryChunk != NULL)
			geometryChunk->ref();
	}
	
	return (geometryChunk != NULL);
}

bool HeightMapRenderer::TerrainNode::canRenderChildren() {
	bool canRender = true;
	for (int i = 0; i < 4; i++) {
		if (children[i] == NULL)
			children[i] = new TerrainNode(childKey(i), renderer);
		
		if (!children[i]->getChunks(false)) {
			canRender = false;
		}
	}
	return canRender;
}

void HeightMapRenderer::TerrainNode::destroyChildren() {
	for (int i = 0; i < 4; i++) {
		if (children[i]) {
			delete children[i];
			children[i] = NULL;
		}
	}
}



HeightMapRenderer::HeightMapRenderer(
	HeightMap *hm, 
	GeometryChunkDB *chunkDB, 
	RenderBackend *rb
)
	: backend(rb)
	, _heightMap(hm)
	, _chunkDB(chunkDB)
	, _detailThreshold(1.0f)
	, _lowestChunkSize(GeometryChunk::SIZE)
	, _showWireframe(false)
{
	rootNode = new TerrainNode(ChunkKey(), this);
}

HeightMapRenderer::~HeightMapRenderer() {
	delete rootNode;
}

bool HeightMapRenderer::shouldRenderNodeChildren(TerrainNode *node, float size, float dist)
{
	if (size <= _lowestChunkSize || !node->canRenderChildren())
		return false;
		
	// we could render children, so if we cant render THIS node, render them instead!
	if (!node->getChunks(false))
		return true;
	
	// render small levels
	if (node->level() < 2)
		return true;
	
	// check ruggedness
	float ruggedFactor = 0.001f + node->geometryChunk->ruggedness * 8;
	float relSize = size / _heightMap->size();
	float relDist = dist / _heightMap->size();
	float detail = ruggedFactor * relSize / sqrt(relDist);
	return (detail > _detailThreshold);
}

void HeightMapRenderer::traverse(HeightMapRenderer::TerrainNode *node, RenderInfo *renderInfo) {
	// get position, extens of node
	float x, y, size;
	node->getAbsolutes((float) _heightMap->size(), x, y, size);
	
	// check distance from viewer to this node
	float nearx = MathUtil::clamp(renderInfo->eye[0], x, x+size);
	float neary = MathUtil::clamp(renderInfo->eye[1], y, y+size);
	float nearz = _heightMap->heightAt(nearx, neary);
	float dist = MathUtil::dist(nearx, neary, nearz, renderInfo->eye[0], renderInfo->eye[1], renderInfo->eye[2]);
	
	// should node be rendered directly?
	if (shouldRenderNodeChildren(node, size, dist)) {
		for (int i = 0; i < 4; i++)
			traverse(node->children[i], renderInfo);
	}
	else {
		// render this node
		node->getChunks(true);
		node->destroyChildren();
		node->geometryChunk->touch(renderInfo->frame);
		doRenderNode(node);
	}
}

void HeightMapRenderer::createUniforms() {
	backend->createUniformFloat("TerrainMinHeight");
	backend->createUniformFloat("TerrainMaxHeight");
	backend->createUniformInt("ChunkSize");
	backend->createUniformVec2("TerrainVertexOffset");
	backend->createUniformFloat("TerrainVertexMultiplier");
	backend->createUniformInt("SurfaceCount");
	backend->createUniformFloat("TerrainRuggedness");
}

void HeightMapRenderer::addGlobalTextures(const std::string &name, const RenderBackend::TextureList &textures)
{
	backend->createUniformTexture(name, textures.size());
	_globalTextures[name] = textures;
}

void HeightMapRenderer::render() {
	_chunkDB->finishJobs();
	
	backend->startRendering();
	
	backend->setUniform("TerrainMinHeight", _heightMap->minHeight());
	backend->setUniform("TerrainMaxHeight", _heightMap->maxHeight());
	backend->setUniform("ChunkSize", GeometryChunk::SIZE);
	backend->setUniform("TerrainSize", _heightMap->size());
	backend->setUniform("SurfaceCount", Terrain::SURFACE_COUNT);
	
	for (GlobalTextureMap::iterator it = _globalTextures.begin(); it != _globalTextures.end(); ++it)
	{
		backend->bindTextures(it->second);
		backend->setUniformArrayTex(it->first, it->second);
	}
	
	RenderInfo info = backend->getRenderInfo();
	traverse(rootNode, &info);
	
	backend->finishRendering();
}

void HeightMapRenderer::doRenderNode(TerrainNode *node) {
	float x, y, size;
	
	node->getAbsolutes((float) _heightMap->size(), x, y, size);
	
	// set position/scale uniforms
	backend->setUniform("TerrainVertexMultiplier", size / GeometryChunk::SIZE);
	backend->setUniform("TerrainVertexOffset", x, y);
	backend->setUniform("TerrainRuggedness", node->geometryChunk->ruggedness);
	
	// make sure geometry is buffered
	if (node->bufferedGeom == NULL)
		node->bufferedGeom = backend->createGeometryBuffer(node->geometryChunk);
	
	backend->render(node->bufferedGeom);
}


}
