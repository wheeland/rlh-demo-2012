#include "terrainrenderer.h"
#include "util/math.h"


// uniform names
namespace {
	const std::string SURFACE_TEXTURES = "surfaceTexture";
	const std::string SURFACE_SCALINGS = "surfaceScale";
	const std::string INTENSITY_MAPS = "surfaceIntensity";
	const std::string INTENSITY_OFFSET = "surfaceIntensityOffset";
	const std::string INTENSITY_SCALING = "surfaceIntensityScale";
}

			
namespace Terrain {


TerrainRenderer::TerrainNode::TerrainNode(const ChunkKey &k, Terrain *t)
	: ChunkKey(k), terrain(t), geometryChunk(NULL), surfaceChunk(NULL), bufferedGeom(NULL)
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
	
	if (surfaceChunk == NULL) {
		surfaceChunk = terrain->getSurfaceChunkDB()->request(*this, waitForCompletion);
		
		if (surfaceChunk != NULL)
			surfaceChunk->ref();
	}
	
	return (geometryChunk && surfaceChunk);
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
	, createdTextureUniformArrays(false)
{
	rootNode = new TerrainNode(ChunkKey(), t);
}

TerrainRenderer::~TerrainRenderer() {
	delete rootNode;
}

void TerrainRenderer::traverse(TerrainRenderer::TerrainNode *node, RenderInfo *renderInfo) {
	// get position, extens of node
	float x, y, size;
	node->getAbsolutes((float) terrain->size(), x, y, size);
	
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
		node->geometryChunk->touch(renderInfo->frame);
		node->surfaceChunk->touch(renderInfo->frame);
		doRenderNode(node);
	}
}

void TerrainRenderer::render() {
	terrain->checkFinishedJobs();
	
	backend->startRendering();
	
	if (!createdTextureUniformArrays) {
//		backend->createUniformArrayTextures(SURFACE_TEXTURES, 8);
//		backend->createUniformArrayFloats(SURFACE_SCALINGS, 8);
//		backend->createUniformArrayTextures(INTENSITY_MAPS, 8);
	}
	
	backend->setUniform("terrainMinHeight", terrain->minHeight());
	backend->setUniform("terrainMaxHeight", terrain->maxHeight());
	backend->setUniform("chunkSize", GeometryChunk::SIZE);
	
	RenderInfo info = backend->getRenderInfo();
	traverse(rootNode, &info);
	
	backend->finishRendering();
}

void TerrainRenderer::doRenderNode(TerrainNode *node) {
	float x, y, size;
	
	node->getAbsolutes((float) terrain->size(), x, y, size);
	
	// set position/scale uniforms
	backend->setUniform("terrainVertexMultiplier", size / GeometryChunk::SIZE);
	backend->setUniform("terrainVertexOffset", x, y);
	
	// gather all used textures
	RenderBackend::TextureList usedTextures;
	const std::vector<SurfaceChunk::Detail> &details = node->surfaceChunk->details();
	for (int i = 0; i < details.size(); i++) {
		usedTextures.push_back(details[i].surface->terrainTexture().texture);
		usedTextures.push_back(details[i].intensityMap);
	}
//	backend->bindTextures(usedTextures);
	
	// compute offset+scale for intensity map - one intensity map may be used
	// by more than one chunk, so we may have to use only parts of the whole
	// texture
	float ix, iy, isize;
	node->surfaceChunk->getAbsolutes((float) terrain->size(), ix, iy, isize);
	float iScale = isize / size;
	float iOffsetX = (x-ix) / isize;
	float iOffsetY = (y-iy) / isize;
	
	// set surface textures and intensity map uniforms
	for (int i = 0; i < details.size(); i++) {
//		backend->setUniform(SURFACE_TEXTURES, details[i].surface->terrainTexture().texture, i);
//		backend->setUniform(SURFACE_SCALINGS, details[i].surface->terrainTexture().spacing, i);
//		backend->setUniform(INTENSITY_MAPS, details[i].intensityMap, i);
//		backend->setUniform(INTENSITY_OFFSET, iOffsetX, iOffsetY, i);
//		backend->setUniform(INTENSITY_SCALING, iScale, i);
	}
//	backend->setUniform("terrainSurfaceCount", (int)details.size());
	
	// make sure geometry is buffered
	if (node->bufferedGeom == NULL)
		node->bufferedGeom = backend->createGeometryBuffer(node->geometryChunk);
	
	backend->render(node->bufferedGeom);
}


}
