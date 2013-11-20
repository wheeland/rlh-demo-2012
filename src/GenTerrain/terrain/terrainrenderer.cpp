#include "terrainrenderer.h"
#include "TerrainUtil/mathutil.h"


// uniform names
namespace {
	const std::string SURFACE_TEXTURES = "surfaceTexture";
	const std::string SURFACE_SCALINGS = "surfaceScale";
	const std::string INTENSITY_MAPS = "surfaceIntensity";
	const std::string INTENSITY_OFFSET = "surfaceIntensityOffset";
	const std::string INTENSITY_SCALING = "surfaceIntensityScale";
}

			
namespace Terrain {


TerrainRenderer::TerrainNode::TerrainNode(const ChunkKey &k, TerrainRenderer *r)
	: ChunkKey(k), renderer(r), geometryChunk(NULL), bufferedGeom(NULL), surfaceChunk(NULL)
{
//	printf(" TerrainNode(%d,%d,%d) terrain=%p\n", level(), x(), y(), r->terrain);
	getChunks(false);
	for (int i = 0; i < 4; i++) {
		children[i] = NULL;
	}
}

TerrainRenderer::TerrainNode::~TerrainNode() {
//	printf("~TerrainNode(%d,%d,%d)\n", level(), x(), y());
	if (geometryChunk != NULL) {
		if (renderer->terrain) {
			geometryChunk->unref();
			renderer->terrain->getGeometryChunkDB()->release(geometryChunk);
		}
	}
	
	if (surfaceChunk != NULL) {
		if (renderer->terrain) {
			surfaceChunk->unref();
			renderer->terrain->getSurfaceChunkDB()->release(surfaceChunk);
		}
	}
	
	destroyChildren();
}

bool TerrainRenderer::TerrainNode::getChunks(bool waitForCompletion) {
	if (geometryChunk == NULL) {
		geometryChunk = renderer->terrain->getGeometryChunkDB()->request(*this, waitForCompletion);

		if (geometryChunk != NULL)
			geometryChunk->ref();
	}
	
	if (surfaceChunk == NULL) {
		surfaceChunk = renderer->terrain->getSurfaceChunkDB()->request(*this, waitForCompletion);
		
		if (surfaceChunk != NULL)
			surfaceChunk->ref();
	}
	
	return (geometryChunk && surfaceChunk);
}

bool TerrainRenderer::TerrainNode::canRenderChildren() {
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
	, _detailThreshold(0.01f)
	, _lowestChunkSize(GeometryChunk::SIZE)
	, _showWireframe(false)
	, _heightFactor(1.0f)
{
	rootNode = new TerrainNode(ChunkKey(), this);
	noise2D = TextureManager::instance()->generateNoiseTexture(512, 4, 4.0);
	precipitation = TextureManager::instance()->createTexture(t->getPrecipitation(), "Precipitation map");
	precipitation->setWrapMode(Texture::CLAMP_TO_EDGE);
}

TerrainRenderer::~TerrainRenderer() {
	terrain = 0;
	delete noise2D;
	delete rootNode;
}

void TerrainRenderer::traverse(TerrainRenderer::TerrainNode *node, RenderInfo *renderInfo) {
	// get position, extens of node
	float x, y, size;
	node->getAbsolutes((float) terrain->totalSize(), x, y, size);
	
	// check distance from viewer to this node
	float nearx = MathUtil::fclamp(renderInfo->eye[0], x, x+size);
	float neary = MathUtil::fclamp(renderInfo->eye[1], y, y+size);
	float nearz = terrain->getHeightMap()->heightAt(nearx, neary);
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
		if (!renderChildren) {
			node->destroyChildren();
		}
		node->geometryChunk->touch(renderInfo->frame);
		node->surfaceChunk->touch(renderInfo->frame);
		doRenderNode(node);
	}
}

void TerrainRenderer::createUniforms() {
	backend->createUniformFloat("terrainMinHeight");
	backend->createUniformFloat("terrainMaxHeight");
	backend->createUniformInt("chunkSize");
	backend->createUniformVec2("terrainVertexOffset");
	backend->createUniformFloat("terrainVertexMultiplier");
	backend->createUniformFloat("heightFactor");
	backend->createUniformTexture(SURFACE_TEXTURES, 8);
	backend->createUniformTexture(INTENSITY_MAPS, 8);
	backend->createUniformFloat(SURFACE_SCALINGS, 8);
}

void TerrainRenderer::render() {
	terrain->checkFinishedJobs();
	
	backend->startRendering();
	
	backend->setUniform("terrainMinHeight", terrain->getHeightMap()->minHeight());
	backend->setUniform("terrainMaxHeight", terrain->getHeightMap()->maxHeight());
	backend->setUniform("chunkSize", GeometryChunk::SIZE);
	backend->setUniform("heightFactor", _heightFactor);
	backend->setUniform("terrainSize", terrain->totalSize());
	
	RenderInfo info = backend->getRenderInfo();
	traverse(rootNode, &info);
	
	backend->finishRendering();
}

void TerrainRenderer::doRenderNode(TerrainNode *node) {
	float x, y, size;
	
	node->getAbsolutes((float) terrain->totalSize(), x, y, size);
	
	// set position/scale uniforms
	backend->setUniform("terrainVertexMultiplier", size / GeometryChunk::SIZE);
	backend->setUniform("terrainVertexOffset", x, y);
	
	// gather all used textures
	RenderBackend::TextureList usedTextures;
	RenderBackend::TextureList surfTexs;
	RenderBackend::TextureList intMaps;
	std::vector<float> surfScalings;
	
	const std::vector<SurfaceChunk::Detail> &details = node->surfaceChunk->details();
	
	for (unsigned int i = 0; i < details.size(); i++) {
		Texture *surfaceTexture = details[i].surface->terrainTexture().texture;
		Texture *intensityMap = details[i].intensityMap;
		
		usedTextures.push_back(surfaceTexture);
		usedTextures.push_back(intensityMap);
		
		surfTexs.push_back(surfaceTexture);
		intMaps.push_back(intensityMap);
		surfScalings.push_back(details[i].surface->terrainTexture().spacing);
	}
	
	// bind textures
	usedTextures.push_back(noise2D);
	usedTextures.push_back(precipitation);
	backend->bindTextures(usedTextures);
	
	// compute offset+scale for intensity map - one intensity map may be used
	// by more than one chunk, so we may have to use only parts of the whole
	// texture
	float ix, iy, isize;
	node->surfaceChunk->getAbsolutes((float) terrain->totalSize(), ix, iy, isize);
	float iScale = size / isize;
	float iOffsetX = (x-ix) / isize;
	float iOffsetY = (y-iy) / isize;
	
	// set surface textures and intensity map uniforms
	backend->setUniformArrayTex(SURFACE_TEXTURES, surfTexs);
	backend->setUniformArrayTex(INTENSITY_MAPS, intMaps);
	backend->setUniformArrayF(SURFACE_SCALINGS, &surfScalings.front(), surfScalings.size());
	backend->setUniform(INTENSITY_OFFSET, iOffsetX, iOffsetY);
	backend->setUniform(INTENSITY_SCALING, iScale);
	backend->setUniform("terrainSurfaceCount", (int)details.size());
	backend->setUniform("noiseTexture", noise2D);
	backend->setUniform("precipitationMap", precipitation);
	
	// make sure geometry is buffered
	if (node->bufferedGeom == NULL)
		node->bufferedGeom = backend->createGeometryBuffer(node->geometryChunk);
	
	backend->render(node->bufferedGeom);
}


}
