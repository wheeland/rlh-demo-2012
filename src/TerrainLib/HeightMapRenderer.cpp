#include "HeightMapRenderer.h"
#include "RlhUtil/mathutil.h"


// uniform names
namespace {
	const std::string SURFACE_TEXTURES = "surfaceTexture";
	const std::string SURFACE_SCALINGS = "surfaceScale";
	const std::string INTENSITY_MAPS = "surfaceIntensity";
	const std::string INTENSITY_OFFSET = "surfaceIntensityOffset";
	const std::string INTENSITY_SCALING = "surfaceIntensityScale";
}

			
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
	, _detailThreshold(0.01f)
	, _lowestChunkSize(GeometryChunk::SIZE)
	, _showWireframe(false)
{
	rootNode = new TerrainNode(ChunkKey(), this);
}

HeightMapRenderer::~HeightMapRenderer() {
	delete rootNode;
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
	float detail = size / (dist * GeometryChunk::SIZE);
	bool renderChildren = (size > _lowestChunkSize) && (detail > _detailThreshold);
	
	if (renderChildren && node->canRenderChildren()) {
		for (int i = 0; i < 4; i++)
			traverse(node->children[i], renderInfo);
		return;
	}
	
	// render this node
	if (node->getChunks(true)) {
		if (!renderChildren) {
			node->destroyChildren();
		}
		node->geometryChunk->touch(renderInfo->frame);
		doRenderNode(node);
	}
}

void HeightMapRenderer::createUniforms() {
	backend->createUniformFloat("terrainMinHeight");
	backend->createUniformFloat("terrainMaxHeight");
	backend->createUniformInt("chunkSize");
	backend->createUniformVec2("terrainVertexOffset");
	backend->createUniformFloat("terrainVertexMultiplier");
}

void HeightMapRenderer::addGlobalTextures(
	const std::string &name, const RlhUtil::Texture *const *textures, int count
)
{
	backend->createUniformTexture(name, count);
	
	for (int i = 0; i < count; i++)
		_globalTextures[name].push_back(textures[i]);
}

void HeightMapRenderer::render() {
	_chunkDB->finishJobs();
	
	backend->startRendering();
	
	backend->setUniform("terrainMinHeight", _heightMap->minHeight());
	backend->setUniform("terrainMaxHeight", _heightMap->maxHeight());
	backend->setUniform("chunkSize", GeometryChunk::SIZE);
	backend->setUniform("terrainSize", _heightMap->size());
	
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
	backend->setUniform("terrainVertexMultiplier", size / GeometryChunk::SIZE);
	backend->setUniform("terrainVertexOffset", x, y);
	
	// make sure geometry is buffered
	if (node->bufferedGeom == NULL)
		node->bufferedGeom = backend->createGeometryBuffer(node->geometryChunk);
	
	backend->render(node->bufferedGeom);
}


}
