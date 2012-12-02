#include "terrain/osg/drawable.h"

#include <osgDB/ReadFile>
#include <cstring>


namespace Terrain {


TerrainDrawable::TerrainDrawable(Terrain *t)
	: osg::Drawable()
	, terrain(t)
	, renderer(new TerrainRenderer(t, this))
	, currFrame(0)
	, lastChunksDrawn(0)
{
	setUseDisplayList(false);
}


TerrainDrawable::TerrainDrawable(const TerrainDrawable &other, const osg::CopyOp &copyop)
	: osg::Drawable(other, copyop)
	, terrain(other.terrain)
	, renderer(other.renderer)
	, currFrame(other.currFrame)
	, lastChunksDrawn(0)
{
	setUseDisplayList(false);
}


TerrainDrawable::~TerrainDrawable() {
	delete renderer;
}


void TerrainDrawable::startRendering() {
	// make sure shaders are loaded
	if (!terrainProgram.valid()) {
		terrainProgram = new osg::Program();
		terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, vertShaderSource()));
		terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, fragShaderSource()));
	}
	
	// use shader program
	osg::StateSet *ss = new osg::StateSet();
	ss->setAttributeAndModes(terrainProgram.get());
	
	currState->pushStateSet(ss);
	currState->apply();
	
	setUniform("showWireframe", false);
	setUniform("wireframeColor", 0, 0, 0, 1);
	
	chunksDrawn = 0;
}


void TerrainDrawable::finishRendering() {
	currState->popStateSet();
	lastChunksDrawn = chunksDrawn;
}


RenderInfo TerrainDrawable::getRenderInfo() {
	RenderInfo info;
	info.frame = currFrame;
	
	osg::Matrixf modelview = currState->getModelViewMatrix();
	osg::Vec3f from, to, up;
	modelview.getLookAt(from, to, up);
	
	for (int i = 0; i < 3; i++) {
		info.eye[i] = from._v[i];
		info.direction[i] = (to._v[i] - from._v[i]);
	}
	
	return info;
}


Texture *TerrainDrawable::createTexture(osg::Image *image) {
	OsgTexture *tex = new OsgTexture();
	tex->texture = new osg::Texture2D(image);
	return tex;
}


Texture *TerrainDrawable::loadTexture(const std::string &path) {
	return createTexture(osgDB::readImageFile(path));
}


Texture *TerrainDrawable::createTexture(const Bitmap *bitmap) {
	GLenum pixelFormat;
	
	switch (bitmap->bytesPerPixel()) {
		case 1: pixelFormat = GL_RED; break;
		case 2: pixelFormat = GL_RG; break;
		case 3: pixelFormat = GL_RGB; break;
		case 4: pixelFormat = GL_RGBA; break;
		default: pixelFormat = GL_RED;
	}
	
	osg::Image *img = new osg::Image();
	img->allocateImage(bitmap->width(), bitmap->height(), 1, pixelFormat, GL_UNSIGNED_BYTE);
	memcpy(img->data(), bitmap->pixels(), bitmap->memorySize());
	
	return createTexture(img);
}


void TerrainDrawable::setUniform(std::string name, int value) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::INT)->set(value);
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, bool value) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::BOOL)->set(value);
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, float value) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::FLOAT)->set(value);
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, float x, float y) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC2)->set(osg::Vec2f(x, y));
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, float x, float y, float z) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC3)->set(osg::Vec3f(x, y, z));
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, float x, float y, float z, float w) {
	osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
	sset->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC4)->set(osg::Vec4f(x, y, z, w));
	currState->apply(sset);
}

void TerrainDrawable::setUniform(std::string name, Texture *sampler) {
	int unit = textureUnit(sampler);
	if (unit >= 0) {
		osg::ref_ptr<osg::StateSet> sset = new osg::StateSet();
		sset->getOrCreateUniform(name, osg::Uniform::SAMPLER_2D)->set((unsigned int) unit);
		currState->apply(sset);
	}
}

void TerrainDrawable::render(BufferedGeometry *buff) {
	currState->unbindVertexBufferObject();
	currState->unbindElementBufferObject();
	currState->disableAllVertexArrays();
	currState->disableVertexAttribPointersAboveAndIncluding(0);
	
	GeometryChunk *geom = buff->geometryChunk;
	currState->setVertexPointer(3, GL_FLOAT, 0, &geom->vertices[0]);
	
	// draw terrain and ribbon
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, geom->terrainIndices.size(), 
			GL_UNSIGNED_SHORT, &geom->terrainIndices[0], 1);
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, geom->ribbonIndices.size(),
			GL_UNSIGNED_SHORT, &geom->ribbonIndices[0], 1);
	
	// draw wireframe?
	if (showWireframe()) {
		glDepthFunc(GL_LEQUAL);
		setUniform("showWireframe", true);
		glLineWidth(1.0);
		currState->glDrawElementsInstanced(GL_LINE_STRIP, geom->wireframeIndices.size(), 
				GL_UNSIGNED_SHORT, &geom->wireframeIndices[0], 1);
		setUniform("showWireframe", false);
		glDepthFunc(GL_LESS);
	}
	
/*
	GlVbo *vbo = static_cast<GlVbo*>(geom);
	int contextID = currState->getContextID();
	
	// bind vertex attribute arrays to vertex buffer
	currState->bindVertexBufferObject(vbo->vertexData->getOrCreateGLBufferObject(contextID));
	
	// draw terrain+ribbons
	currState->bindElementBufferObject(vbo->indexData->getOrCreateGLBufferObject(contextID));
	
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, vbo->terrainIndicesCount, GL_UNSIGNED_SHORT, (void*) 0, 1);
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, vbo->ribbonIndicesCount, GL_UNSIGNED_SHORT, (void*) (vbo->terrainIndicesCount * sizeof(unsigned short)), 1);
	
	// draw wireframe?
	if (showWireframe()) {
		glDepthFunc(GL_LEQUAL);
		setUniform("showWireframe", true);
		glLineWidth(1.0);
		glDrawElements(GL_LINE_STRIP, vbo->wireframeIndicesCount,
				GL_UNSIGNED_SHORT, (void*) ((vbo->terrainIndicesCount + vbo->ribbonIndicesCount) * sizeof(unsigned short)));
		setUniform("showWireframe", false);
		glDepthFunc(GL_LESS);
	}
*/
	
	chunksDrawn++;
}


void TerrainDrawable::doBindTexture(Texture *tex, int unit) {
	OsgTexture *osgTex = static_cast<OsgTexture*>(tex);
	currState->applyTextureAttribute(unit, osgTex->texture.get());
}

void TerrainDrawable::doUnbindTexture(int unit) {
}

int TerrainDrawable::maxTextureUnits() {
	// #define GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS 0x8B4D
	// glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS 0x8B4D, &units);
	return 16;
}

void TerrainDrawable::drawImplementation(osg::RenderInfo &renderInfo) const {
	currRenderInfo = &renderInfo;
	currState = renderInfo.getState();
	
	renderer->render();
	
	// reset state
	currState->dirtyAllModes();
	currState->dirtyAllAttributes();
	currState->dirtyVertexPointer();
	currState->dirtyNormalPointer();
	currState->apply();
	
	currFrame++;
}



TerrainDrawable::GlVbo::GlVbo(GeometryChunk *geom)
	: BufferedGeometry(geom)
{
/*
	// sizes
	int vertexCount = geom->vertices.size() / 3;
	normalOffset = geom->vertices.size() * sizeof(float);
	terrainIndicesCount = geom->terrainIndices.size();
	ribbonIndicesCount = geom->ribbonIndices.size();
	wireframeIndicesCount = geom->wireframeIndices.size();
	
	// create vertex attribute array
	osg::Vec3Array *vertexArray = new osg::Vec3Array();
	vertexArray->reserve(vertexCount * 2);
	memcpy(&(*vertexArray)[0], &geom->vertices[0], vertexCount * 3 * sizeof(float));
	memcpy(&(*vertexArray)[vertexCount], &geom->normals[0], vertexCount * 3 * sizeof(float));
	
	// create index array
	int c1 = terrainIndicesCount;
	int c2 = terrainIndicesCount + ribbonIndicesCount;
	osg::DrawElementsUShort *indexArray = new osg::DrawElementsUShort();
	indexArray->reserve(terrainIndicesCount + ribbonIndicesCount + wireframeIndicesCount);
	memcpy(&(*indexArray)[0], 	&geom->terrainIndices[0],	terrainIndicesCount * sizeof(unsigned short));
	memcpy(&(*indexArray)[c1],	&geom->ribbonIndices[0],	ribbonIndicesCount * sizeof(unsigned short));
	memcpy(&(*indexArray)[c2],	&geom->wireframeIndices[0],	wireframeIndicesCount * sizeof(unsigned short));

	// create buffer objects
	vertexData = new osg::VertexBufferObject();
	indexData = new osg::ElementBufferObject();	
	vertexData->addArray(vertexArray);
	indexData->addDrawElements(indexArray);
*/
}

TerrainDrawable::BufferedGeometry *TerrainDrawable::doCreateGeometryBuffer(GeometryChunk *geom) {
	return new GlVbo(geom);
}

void TerrainDrawable::doDeleteGeometryBuffer(TerrainDrawable::BufferedGeometry *buffered) {
	if (buffered != NULL) {
		GlVbo *vbo = static_cast<GlVbo*>(buffered);
		delete vbo;
	}
}

void TerrainDrawable::accept(osg::PrimitiveFunctor &pf) const {
	int s = GeometryChunk::SIZE;
	for (int i = 0; i < lastChunksDrawn; i++) {
		pf.setVertexArray((s+1)*(s+5), (const osg::Vec3*) NULL);
		pf.drawElements(GL_TRIANGLE_STRIP, (s+1) * s * 2, (const GLushort*) NULL);
		pf.drawElements(GL_TRIANGLE_STRIP, 8*s + 2, (const GLushort*) NULL);
		if (showWireframe())
			pf.drawElements(GL_LINE_STRIP, (s+1)*(s+1)*2, (const GLushort*) NULL);
	}
}

osg::BoundingBox TerrainDrawable::computeBound() const {
	return osg::BoundingBox(0, 0, terrain->minHeight(), terrain->size(), terrain->size(), terrain->maxHeight());
}
		

}
