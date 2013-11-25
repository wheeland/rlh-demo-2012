#include "RenderBackend.h"

#include <cstdio>
#include <set>


namespace Terrain {


RenderBackend::RenderBackend() {
	initializedTextureArrays = false;
	textureBindCounter = 1;
}

RenderBackend::~RenderBackend() {
	for (typename ChunkMap<BufferedGeometry*>::iterator it = bufferedGeometry.begin(); it != bufferedGeometry.end(); ++it) {
		delete it->second;
	}
}

void RenderBackend::assertTextureArrays() {
	if (!initializedTextureArrays) {
		textureToUnit.clear();
		boundTextures.resize(maxTextureUnits());
		initializedTextureArrays = true;
	}
}

void RenderBackend::bindTexture(const RlhUtil::Texture *tex, int unit) {
	assertTextureArrays();
	
	if (boundTextures[unit].texture != NULL) {
		if (boundTextures[unit].texture == tex) {
			boundTextures[unit].counter = textureBindCounter++;
			return;
		}
		boundTextures[unit].texture->unbind();
		textureToUnit.erase(boundTextures[unit].texture);
	}
	
	textureToUnit[tex] = unit;
	boundTextures[unit].texture = tex;
	boundTextures[unit].counter = textureBindCounter++;
	tex->bind(unit);
	doBindTexture(tex, unit);
}

void RenderBackend::unbindTexture(const RlhUtil::Texture *tex) {
	assertTextureArrays();
	
	if (textureToUnit.count(tex)) {
		unbindTexture(textureToUnit[tex]);
	}
}

void RenderBackend::unbindTexture(int unit) {
	assertTextureArrays();
	
	if (boundTextures[unit].texture != NULL) {
		textureToUnit.erase(boundTextures[unit].texture);
		
		boundTextures[unit].texture->unbind();
		
		boundTextures[unit].texture = NULL;
		boundTextures[unit].counter = 0;
		
		doUnbindTexture(unit);
	}
}

int RenderBackend::textureUnit(const RlhUtil::Texture *tex) {
	if (textureToUnit.count(tex)) {
		return textureToUnit[tex];
	}
	return -1;
}

int RenderBackend::getBindSpot() {
	int oldestIndex = 0;
	
	// search for free spot or oldest texture
	for (unsigned int i = 0; i < boundTextures.size(); i++) {
		if (boundTextures[i].texture == NULL)
			return i;
			
		if (boundTextures[i].counter < boundTextures[oldestIndex].counter)
			oldestIndex = i;
	}
	
	return oldestIndex;
}

void RenderBackend::bindTextures(const TextureList &textures) {
	assertTextureArrays();
	
	std::set<const RlhUtil::Texture*> alreadyBound;
	
	// check what textures are already bound and make sure the according
	// texture units are not used again. also update frame
	for (unsigned int i = 0; i < textures.size(); i++) {
		if (textureToUnit.count(textures[i]) && alreadyBound.count(textures[i]) == 0) {
			int unit = textureToUnit[textures[i]];
			alreadyBound.insert(textures[i]);
			boundTextures[unit].counter = textureBindCounter++;
			doBindTexture(textures[i], unit);
		}
	}
	
	// bind textures that are unbound yet
	for (unsigned int i = 0; i < textures.size(); i++) {
		if (!textureToUnit.count(textures[i])) {
			bindTexture(textures[i], getBindSpot());
		}
	}
}

void RenderBackend::setUniform(std::string name, float x, float y) {
	float vals[] = {x,y};
	setUniformArray2F(name, vals, 1);
}

void RenderBackend::setUniform(std::string name, float x, float y, float z) {
	float vals[] = {x,y,z};
	setUniformArray3F(name, vals, 1);
}

void RenderBackend::setUniform(std::string name, float x, float y, float z, float w) {
	float vals[] = {x,y,z,w};
	setUniformArray4F(name, vals, 1);
}

void RenderBackend::setUniformArrayTex(std::string name, const RlhUtil::Texture *const *samplers, int count) {
	// get bind locations
	int *vals = new int[count];
	for (int i = 0; i < count; i++) {
		vals[i] = textureUnit(samplers[i]);
	}
	
	setUniformArrayI(name, vals, count);
	delete vals;
}

void RenderBackend::setUniformArrayTex(std::string name, const RenderBackend::TextureList &textures) {
	setUniformArrayTex(name, &textures.front(), textures.size());
}

RenderBackend::BufferedGeometry *RenderBackend::createGeometryBuffer(GeometryChunk *geom) {
	if (bufferedGeometry.count(*geom)) {
		return bufferedGeometry[*geom];
	}
	return (bufferedGeometry[*geom] = doCreateGeometryBuffer(geom));
}

void RenderBackend::deleteGeometryBuffer(RenderBackend::BufferedGeometry *buffered) {
	if (bufferedGeometry.count(*buffered->geometryChunk)) {
		bufferedGeometry.erase(*buffered->geometryChunk);
	}
	delete buffered;
}

static std::string _fragShaderSource;
static std::string _vertShaderSource;
static std::string _noiseShaderSource;

void RenderBackend::setShaderSource(const std::string &frag, const std::string &vert, const std::string &noise) {
	_fragShaderSource = frag;
	_vertShaderSource = vert;
	_noiseShaderSource = noise;
}

const std::string& RenderBackend::fragShaderSource() { return _fragShaderSource; };
const std::string& RenderBackend::vertShaderSource() { return _vertShaderSource; };
const std::string& RenderBackend::noiseShaderSource() { return _noiseShaderSource; };

}
