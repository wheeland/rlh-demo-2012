#include "HeightMapDrawable.h"
#include "RlhOsg/OsgTexture.h"

#include <osgDB/ReadFile>

#include <cstring>



HeightMapDrawable::HeightMapDrawable(Terrain::HeightMap *hm, Terrain::GeometryChunkDB *chunkDB, bool ownObjects)
	: osg::Drawable()
	, _heightMap(hm)
	, _chunkDB(chunkDB)
	, renderer(new Terrain::HeightMapRenderer(hm, chunkDB, this))
	, currFrame(0)
	, currRenderInfo(NULL)
	, currState(NULL)
	, _extensions(NULL)
	, lastChunksDrawn(0)
{
	setUseDisplayList(false);

	_ownObjects = ownObjects;
	
	// load shaders
	terrainProgram = new osg::Program();
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, vertShaderSource()));
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, noiseShaderSource()));
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, fragShaderSource()));
	terrainProgram->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, noiseShaderSource()));
	getOrCreateStateSet()->setAttributeAndModes(terrainProgram.get());
	
	renderer->createUniforms();
}


HeightMapDrawable::HeightMapDrawable(const HeightMapDrawable &other, const osg::CopyOp &copyop)
	: osg::Drawable(other, copyop)
	, _heightMap(other._heightMap)
	, _chunkDB(other._chunkDB)
	, renderer(other.renderer)
	, currFrame(other.currFrame)
	, lastChunksDrawn(0)
	, terrainProgram(other.terrainProgram.get())
{
	setUseDisplayList(false);
}


HeightMapDrawable::~HeightMapDrawable() {
	delete renderer;
	if (_ownObjects) {
		delete _chunkDB;
		delete _heightMap;
	}
}


void HeightMapDrawable::startRendering() {
	currState->unbindVertexBufferObject();
	currState->unbindElementBufferObject();
	currState->disableAllVertexArrays();
	currState->disableVertexAttribPointersAboveAndIncluding(0);

	setUniform("showWireframe", false);
	setUniform("wireframeColor", 0.0f, 0.0f, 0.0f, 1.0f);
	
	chunksDrawn = 0;
}


void HeightMapDrawable::finishRendering() {
	currState->popStateSet();
	
	currState->dirtyAllVertexArrays();
	currState->dirtyVertexPointer();
	currState->dirtyNormalPointer();
	currState->dirtyVertexAttribPointersAboveAndIncluding(0);
	
	currState->unbindVertexBufferObject();
	currState->unbindElementBufferObject();
	currState->disableAllVertexArrays();
	currState->disableVertexAttribPointersAboveAndIncluding(0);

	lastChunksDrawn = chunksDrawn;
}


Terrain::RenderInfo HeightMapDrawable::getRenderInfo() {
	Terrain::RenderInfo info;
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



void HeightMapDrawable::createUniformFloat(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT, size);
}

void HeightMapDrawable::createUniformInt(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::INT, size);
}

void HeightMapDrawable::createUniformBool(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::BOOL, size);
}

void HeightMapDrawable::createUniformVec2(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC2, size);
}

void HeightMapDrawable::createUniformVec3(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC3, size);
}

void HeightMapDrawable::createUniformVec4(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::FLOAT_VEC4, size);
}

void HeightMapDrawable::createUniformTexture(std::string name, int size) {
	getOrCreateStateSet()->getOrCreateUniform(name, osg::Uniform::SAMPLER_2D, size);
}



void HeightMapDrawable::setUniformArrayI(std::string name, const int *value, int count) {
	if (currState != NULL)
		_extensions->glUniform1iv(currState->getUniformLocation(name), count, value);
	else {
		osg::Uniform *uniform = getOrCreateStateSet()->getUniform(name);
		for (int i = 0; i < count; i++)
			uniform->setElement(i, value[i]);
	}
}

void HeightMapDrawable::setUniformArrayF(std::string name, const float *value, int count) {
	if (currState != NULL)
		_extensions->glUniform1fv(currState->getUniformLocation(name), count, value);
	else {
		osg::Uniform *uniform = getOrCreateStateSet()->getUniform(name);
		for (int i = 0; i < count; i++)
			uniform->setElement(i, value[i]);
	}
}

void HeightMapDrawable::setUniformArray2F(std::string name, const float *value, int count) {
	if (currState != NULL)
		_extensions->glUniform2fv(currState->getUniformLocation(name), count, value);
	else {
		osg::Uniform *uniform = getOrCreateStateSet()->getUniform(name);
		for (int i = 0; i < count; i++)
			uniform->setElement(i, osg::Vec2f(value[2*i], value[2*i + 1]));
	}
}

void HeightMapDrawable::setUniformArray3F(std::string name, const float *value, int count) {
	if (currState != NULL)
		_extensions->glUniform3fv(currState->getUniformLocation(name), count, value);
	else {
		osg::Uniform *uniform = getOrCreateStateSet()->getUniform(name);
		for (int i = 0; i < count; i++)
			uniform->setElement(i, osg::Vec3f(value[3*i], value[3*i + 1], value[3*i + 2]));
	}
}

void HeightMapDrawable::setUniformArray4F(std::string name, const float *value, int count) {
	if (currState != NULL)
		_extensions->glUniform4fv(currState->getUniformLocation(name), count, value);
	else {
		osg::Uniform *uniform = getOrCreateStateSet()->getUniform(name);
		for (int i = 0; i < count; i++)
			uniform->setElement(i, osg::Vec4f(value[4*i], value[4*i + 1], value[4*i + 2], value[3*i + 3]));
	}
}



void HeightMapDrawable::render(BufferedGeometry *buff) {
	OsgBuffer *osgb = static_cast<OsgBuffer*>(buff);
	int contextID = currState->getContextID();
	
	// bind vertex and element buffer objects
	currState->setVertexAttribPointer(0, osgb->vertexArray, false);
	currState->setVertexAttribPointer(1, osgb->normalArray, true);
	currState->setVertexAttribPointer(2, osgb->surfaceArray, true);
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
		glDepthFunc(GL_LEQUAL);
		setUniform("showWireframe", true);
		glLineWidth(1);
		currState->glDrawElementsInstanced(GL_LINE_STRIP, osgb->wireframeIndicesCount,
				GL_UNSIGNED_SHORT, (void*) ofs3, 1);
		setUniform("showWireframe", false);
		glDepthFunc(GL_LESS);
	}
	
	chunksDrawn++;
}


void HeightMapDrawable::doBindTexture(const RlhUtil::Texture *tex, int unit) {
	const RlhOsg::OsgTexture *osgTex = dynamic_cast<const RlhOsg::OsgTexture*>(tex);
	currState->applyTextureAttribute(unit, osgTex->texture.get());
}

void HeightMapDrawable::doUnbindTexture(int unit) {
}

int HeightMapDrawable::maxTextureUnits() {
	int units;
	glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &units);
	return units;
}

void HeightMapDrawable::drawImplementation(osg::RenderInfo &renderInfo) const {
	currRenderInfo = &renderInfo;
	currState = renderInfo.getState();
	
	_extensions = osg::GL2Extensions::Get(currState->getContextID(), true);
	
	renderer->render();
	currFrame++;
}



HeightMapDrawable::OsgBuffer::OsgBuffer(Terrain::GeometryChunk *geom)
	: BufferedGeometry(geom)
{
	// sizes
	terrainIndicesCount = geom->terrainIndices.size();
	ribbonIndicesCount = geom->ribbonIndices.size();
	wireframeIndicesCount = geom->wireframeIndices.size();
	
	// create vertex attribute array
	vertexArray = new osg::Vec3Array();
	for (unsigned int i = 0; i < geom->vertices.size(); i += 3)
		vertexArray->push_back(osg::Vec3f(geom->vertices[i], geom->vertices[i+1], geom->vertices[i+2]));

#ifdef TERRAIN_LIB_STORE_NORMALS_AS_BYTES
	normalArray = new osg::Vec3bArray();
	for (unsigned int i = 0; i < geom->normals.size(); i += 3) {
		normalArray->push_back(osg::Vec3b(geom->normals[i], geom->normals[i+1], geom->normals[i+2]));
	}
#else
	normalArray = new osg::Vec3Array();
	for (unsigned int i = 0; i < geom->normals.size(); i += 3) {
		normalArray->push_back(osg::Vec3(geom->normals[i]/127.f, geom->normals[i+1]/127.f, geom->normals[i+2]/127.f));
	}
#endif
	
	surfaceArray = new osg::Vec4ubArray();
	int intCount = (Terrain::SURFACE_COUNT > 4) ? 4 : Terrain::SURFACE_COUNT;
	for (unsigned int i = 0; i < geom->surfaceIntensities.size(); i += Terrain::SURFACE_COUNT) {
		osg::Vec4ub ints;
		for (int k = 0; k < intCount; k++)
			ints._v[k] = geom->surfaceIntensities[i+k];
		surfaceArray->push_back(ints);
	}
	
	// create index array
	indexArray = new osg::DrawElementsUShort();
	for (unsigned int i = 0; i < terrainIndicesCount; i++)		indexArray->push_back(geom->terrainIndices[i]);
	for (unsigned int i = 0; i < ribbonIndicesCount; i++)		indexArray->push_back(geom->ribbonIndices[i]);
	for (unsigned int i = 0; i < wireframeIndicesCount; i++)	indexArray->push_back(geom->wireframeIndices[i]);
	
	// use one VBO for all vertex attribute arrays
	osg::VertexBufferObject *vbo = new osg::VertexBufferObject();
	vertexArray->setVertexBufferObject(vbo);
	normalArray->setVertexBufferObject(vbo);
	surfaceArray->setVertexBufferObject(vbo);
	indexArray->setElementBufferObject(new osg::ElementBufferObject());
}

HeightMapDrawable::BufferedGeometry *HeightMapDrawable::doCreateGeometryBuffer(Terrain::GeometryChunk *geom) {
	return new OsgBuffer(geom);
}

void HeightMapDrawable::accept(osg::PrimitiveFunctor &pf) const {
	int s = Terrain::GeometryChunk::SIZE;
	
	for (int i = 0; i < lastChunksDrawn; i++) {
		pf.setVertexArray((s+1)*(s+5), (const osg::Vec3*) NULL);
		pf.drawElements(GL_TRIANGLE_STRIP, (s+1) * s * 2, (const GLushort*) NULL);
		pf.drawElements(GL_TRIANGLE_STRIP, 8*s + 2, (const GLushort*) NULL);
		if (showWireframe())
			pf.drawElements(GL_LINE_STRIP, (s+1)*(s+1)*2, (const GLushort*) NULL);
	}
}

osg::BoundingBox HeightMapDrawable::computeBound() const {
	float hmin = _heightMap->minHeight();
	float hmax = _heightMap->maxHeight();
	float hsize = _heightMap->size() / 2.0f;
	return osg::BoundingBox(-hsize, -hsize, hmin, hsize, hsize, hmax);
}

