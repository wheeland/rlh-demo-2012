#include "terrain/osg/drawable.h"
#include "texture.h"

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
	
	// debug: use texure in unit 0
//    texx = new osg::Texture2D(osgDB::readImageFile("data/rock.jpg"));
//    texx->setWrap(osg::Texture::WRAP_S, osg::Texture::REPEAT);
//    texx->setWrap(osg::Texture::WRAP_T, osg::Texture::REPEAT);
	
	// load shaders
	terrainProgram = new osg::Program();
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, vertShaderSource()));
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, fragShaderSource()));
	getOrCreateStateSet()->setAttributeAndModes(terrainProgram.get());
	
	renderer->createUniforms();
//	createUniformTexture("texx");
}


TerrainDrawable::TerrainDrawable(const TerrainDrawable &other, const osg::CopyOp &copyop)
	: osg::Drawable(other, copyop)
	, terrain(other.terrain)
	, renderer(other.renderer)
	, currFrame(other.currFrame)
	, lastChunksDrawn(0)
	, terrainProgram(other.terrainProgram.get())
{
	setUseDisplayList(false);
}


TerrainDrawable::~TerrainDrawable() {
	delete renderer;
}


void TerrainDrawable::startRendering() {
	currState->checkGLErrors("start of TerrainDrawable::startRendering()");
	
	currState->unbindVertexBufferObject();
	currState->unbindElementBufferObject();
	currState->disableAllVertexArrays();
	currState->disableVertexAttribPointersAboveAndIncluding(0);

//	currState->applyTextureAttribute(0, texx.get());
//	setUniform("texx", (int)0);
	
	setUniform("showWireframe", false);
	setUniform("wireframeColor", 0.0f, 0.0f, 0.0f, 1.0f);
	
	currState->checkGLErrors("end of TerrainDrawable::startRendering()");
	chunksDrawn = 0;
}


void TerrainDrawable::finishRendering() {
	currState->checkGLErrors("start of TerrainDrawable::finishRendering()");
	
	currState->popStateSet();
	
//	currState->dirtyAllModes();
//	currState->dirtyAllAttributes();
	currState->dirtyAllVertexArrays();
	currState->dirtyVertexPointer();
	currState->dirtyNormalPointer();
	currState->dirtyVertexAttribPointersAboveAndIncluding(0);
	
	currState->unbindVertexBufferObject();
	currState->unbindElementBufferObject();
	currState->disableAllVertexArrays();
	currState->disableVertexAttribPointersAboveAndIncluding(0);

	lastChunksDrawn = chunksDrawn;
	currState->checkGLErrors("end of TerrainDrawable::finishRendering()");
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



void TerrainDrawable::createUniformFloat(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT, size);
}

void TerrainDrawable::createUniformInt(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::INT, size);
}

void TerrainDrawable::createUniformBool(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::BOOL, size);
}

void TerrainDrawable::createUniformVec2(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC2, size);
}

void TerrainDrawable::createUniformVec3(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC3, size);
}

void TerrainDrawable::createUniformVec4(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC4, size);
}

void TerrainDrawable::createUniformTexture(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::SAMPLER_2D, size);
}



void TerrainDrawable::setUniformArrayI(std::string name, const int *values, int count) {
	_extensions->glUniform1iv(currState->getUniformLocation(name), count, values);
}

void TerrainDrawable::setUniformArrayF(std::string name, const float *values, int count) {
	_extensions->glUniform1fv(currState->getUniformLocation(name), count, values);
}

void TerrainDrawable::setUniformArray2F(std::string name, const float *values, int count) {
	_extensions->glUniform2fv(currState->getUniformLocation(name), count, values);
}

void TerrainDrawable::setUniformArray3F(std::string name, const float *values, int count) {
	_extensions->glUniform3fv(currState->getUniformLocation(name), count, values);
}

void TerrainDrawable::setUniformArray4F(std::string name, const float *values, int count) {
	_extensions->glUniform4fv(currState->getUniformLocation(name), count, values);
}



void TerrainDrawable::render(BufferedGeometry *buff) {
	OsgBuffer *osgb = static_cast<OsgBuffer*>(buff);
	GeometryChunk *geom = buff->geometryChunk;
	int contextID = currState->getContextID();
	
	// bind vertex and element buffer objects
	currState->setVertexPointer(osgb->vertexArray);
	currState->setNormalPointer(osgb->normalArray);
	currState->bindElementBufferObject(osgb->indexArray->getElementBufferObject()->getOrCreateGLBufferObject(contextID));
	
	// draw terrain+ribbons
	int ofs2 = osgb->terrainIndicesCount * sizeof(short);
	int ofs3 = (osgb->terrainIndicesCount + osgb->ribbonIndicesCount) * sizeof(short);
	
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, osgb->terrainIndicesCount, 
			GL_UNSIGNED_SHORT, (void*) 0, 1);
	currState->glDrawElementsInstanced(GL_TRIANGLE_STRIP, osgb->ribbonIndicesCount, 
			GL_UNSIGNED_SHORT, (void*) ofs2, 1);
	
	// draw wireframe?
	if (showWireframe()) {
//		glDepthFunc(GL_LEQUAL);
//		setUniform("showWireframe", true);
//		glLineWidth(1.0);
//		currState->glDrawElementsInstanced(GL_LINE_STRIP, osgb->wireframeIndicesCount,
//				GL_UNSIGNED_SHORT, (void*) ofs3, 1);
//		setUniform("showWireframe", false);
//		glDepthFunc(GL_LESS);
	}
	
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
	
	_extensions = osg::GL2Extensions::Get(currState->getContextID(), true);
	
	renderer->render();
	currFrame++;
}



TerrainDrawable::OsgBuffer::OsgBuffer(GeometryChunk *geom)
	: BufferedGeometry(geom)
{
	// sizes
	terrainIndicesCount = geom->terrainIndices.size();
	ribbonIndicesCount = geom->ribbonIndices.size();
	wireframeIndicesCount = geom->wireframeIndices.size();
	
	// create vertex attribute array
	vertexArray = new osg::Vec3Array();
	for (int i = 0; i < geom->vertices.size(); i += 3)
		vertexArray->push_back(osg::Vec3f(geom->vertices[i], geom->vertices[i+1], geom->vertices[i+2]));
	
	normalArray = new osg::Vec3Array();
	for (int i = 0; i < geom->normals.size(); i += 3) {
		normalArray->push_back(osg::Vec3f(geom->normals[i], geom->normals[i+1], geom->normals[i+2]));
	}
	
	// create index array
	indexArray = new osg::DrawElementsUShort();
	for (int i = 0; i < terrainIndicesCount; i++)	indexArray->push_back(geom->terrainIndices[i]);
	for (int i = 0; i < ribbonIndicesCount; i++)	indexArray->push_back(geom->ribbonIndices[i]);
	for (int i = 0; i < wireframeIndicesCount; i++)	indexArray->push_back(geom->wireframeIndices[i]);
	
	vertexArray->setVertexBufferObject(new osg::VertexBufferObject());
	normalArray->setVertexBufferObject(new osg::VertexBufferObject());
	indexArray->setElementBufferObject(new osg::ElementBufferObject());
}

TerrainDrawable::BufferedGeometry *TerrainDrawable::doCreateGeometryBuffer(GeometryChunk *geom) {
	return new OsgBuffer(geom);
}

void TerrainDrawable::doDeleteGeometryBuffer(TerrainDrawable::BufferedGeometry *buffered) {
	if (buffered != NULL) {
		OsgBuffer *vbo = static_cast<OsgBuffer*>(buffered);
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
