#include <terrain/terrainnode.h>
#include <util.h>
#include <global.h>

#include <cstdio>
#include <cmath>

#ifdef WIN32
#include <windows.h>
#endif
#include <GL/gl.h>


#define USE_SHADERS

TerrainNode::TerrainNode(Terrain *t, const ChunkKey &chunkKey)
	: terrain(t), key(chunkKey), chunkData(0), surfaceChunk(0), children(0), hasChunkData(false)
{
	key.getAbsolutes(t->size(), xStart, yStart, totalSize);
}


TerrainNode::~TerrainNode() {
	releaseChunkData();
	
	if (children) {
		for (int i = 0; i < 4; i++)
			delete children[i];
		delete[] children;
	}
}


int TerrainNode::render(TerrainRenderOptions *options) {
	// every call to render() will result in this node or some of its descendants
	// to have ChunkData
	hasChunkData = true;

	// calculate this chunk's distance to the eye
	const Vec3 &pos = options->eyePos;
	float nearx = fbound(xStart, pos.x, xStart + totalSize);
	float neary = fbound(yStart, pos.y, yStart + totalSize);
	float nearz = terrain->heightAt(nearx, neary);
	float dist = (Vec3(nearx, neary, nearz) - pos).length();
	
	float detail = totalSize / (dist * ChunkData::CHUNK_SIZE);
	
	int count = 0;
	bool renderChildren = (totalSize != ChunkData::CHUNK_SIZE) 
							&& (detail > options->threshold);
	
	if (!renderChildren)
		goto renderThisChunk;
	
	// dont render the terrain directly, but let child nodes do this.
	// create children first if necessary:
	if (children == 0) {
		children = new TerrainNode*[4];

		for (int i = 0; i < 4; i++)
			children[i] = new TerrainNode(terrain, key.childKey(i));
	}
	
	// see if all children may have their ChunkData's already (because 
	// they were still cached in the Terrain)
	for (int i = 0; i < 4; i++)
		if (!children[i]->chunkDataAvailable())
			goto renderThisChunk;
	
	// if the children do so have, render the child nodes
	for (int i = 0; i < 4; i++)
		count += children[i]->render(options);
	
	return count;
	
renderThisChunk:
	// render chunk - may it be because we dont need to render in higher detail,
	// or because the children don't yet have their ChunkNodes.
	// if we ourself dont have our ChunkData yet, we must wait for it.
	chunkDataAvailable(true);
	renderChunkData(options);
	
	// if we have children which should not be rendered, free their chunk data
	if (!renderChildren)
		releaseChildrenChunkData();
	
	return 32*32*2;
}


void TerrainNode::renderChunkData(TerrainRenderOptions *options) {
	glPushMatrix();
	glTranslatef(xStart, yStart, 0);
	float scalefac = totalSize / (float)ChunkData::CHUNK_SIZE;
	glScalef(scalefac, scalefac, 1.0f);
	
	float color[] = {1.0f, 1.0f, 1.0f, 1.0f};
	glColor3f(1, 1, 1);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_LIGHTING);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, color);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, color);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, color);

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, &chunkData->vertices[0]);

#ifdef CALC_TERRAIN_NORMALS
	// activate normal array
	glEnableClientState(GL_NORMAL_ARRAY);
	glNormalPointer(GL_FLOAT, 0, &chunkData->normals[0]);
#endif

#ifdef USE_SHADERS
	ShaderProgram *p = program();
	p->use();
	glUniform2f(p->uniform("chunkPosition"), xStart, yStart);
	glUniform1f(p->uniform("coordMultiplier"), scalefac);

	// gather Surface information for shader uniforms
	const SimpleList<SurfaceChunk::Surface> &surfs = surfaceChunk->surfaces();
	SimpleList<float> surfScalings(surfs.size());
	SimpleList<GLint> surfTextures(surfs.size());
	SimpleList<GLint> surfIntensities(surfs.size());

	// bind textures and prepare uniform arrays
	for (int i = 0; i < surfs.size(); i++) {
		surfScalings.add(surfs[i].surface->terrainTexture().spacing);
		surfTextures.add(surfs[i].surface->terrainTexture().texture->bind());
		surfIntensities.add(surfs[i].intensityMap->bind());
	}

	glUniform1i(p->uniform("surfaceCount"), surfs.size());
	glUniform1fv(p->uniform("surfaceScalings"), surfs.size(), surfScalings.data());
	glUniform1iv(p->uniform("surfaceTextures"), surfs.size(), surfTextures.data());
	glUniform1iv(p->uniform("surfaceIntensities"), surfs.size(), surfIntensities.data());
	
	// if the SurfaceChunk's level doesn't equal this node's level, the 
	// intensity maps have to be shifted
	float intensityOffsetX = 0.0f;
	float intensityOffsetY = 0.0f;
	float intensityFac = 1.0f;
	if (key.level % 2) {
		intensityFac = 0.5f;
		if (key.x % 2)
			intensityOffsetX = 0.5f;
		if (key.y % 2)
			intensityOffsetY = 0.5f;
	}
	glUniform1f(p->uniform("intensityScale"), intensityFac);
	glUniform2f(p->uniform("intensityOffset"), intensityOffsetX, intensityOffsetY);

#else
	// activate the SurfaceChunk's blended texture
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, surfaceChunk->blendedTexture()->glTexture());
	
	// enable automatic generation of texture coordinates
	float planeX = 0.0f, planeY = 0.0f, planeFac = 1.0f / (ChunkData::CHUNK_SIZE);
	if (key.level % 2) {
		planeFac *= 0.5f;
		if (key.x % 2)
			planeX = 0.5f;
		if (key.y % 2)
			planeY = 0.5f;
	}
	glEnable(GL_TEXTURE_GEN_S);
	glEnable(GL_TEXTURE_GEN_T);
	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	float planeS[] = {planeFac, 0, 0, planeX};
	float planeT[] = {0, planeFac, 0, planeY};
	glTexGenfv(GL_S, GL_OBJECT_PLANE, planeS);
	glTexGenfv(GL_T, GL_OBJECT_PLANE, planeT);
#endif
	
	// draw terrain and ribbon
	glDrawElements(GL_TRIANGLE_STRIP, chunkData->terrainIndices.size(), 
			GL_UNSIGNED_SHORT, &chunkData->terrainIndices[0]);
	glDrawElements(GL_TRIANGLE_STRIP, chunkData->ribbonIndices.size(),
			GL_UNSIGNED_SHORT, &chunkData->ribbonIndices[0]);
	
	if (options->showWireframe) {
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_LIGHTING);
		glColor3f(0, 0, 0);
		glLineWidth(options->wireframeThickness);
		glDrawElements(GL_LINE_STRIP, chunkData->wireframeIndices.size(), 
				GL_UNSIGNED_SHORT, &chunkData->wireframeIndices[0]);
	}

#ifdef CALC_TERRAIN_NORMALS
	glDisableClientState(GL_NORMAL_ARRAY);

#ifdef TERRAIN_VISUALIZE_NORMALS
	if (options->showNormals) {
		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		glColor3f(1, 0, 0);
		glBegin(GL_LINES);
		for (int i = 0; i < (ChunkData::CHUNK_SIZE+1)*(ChunkData::CHUNK_SIZE+1); i++) {
			const float *start = &chunkData->vertices[3*i];
			const float *normal = &chunkData->normals[3*i];
			glVertex3fv(start);
			glVertex3f(start[0]+normal[0], start[1]+normal[1], start[2]+normal[2]*scalefac);
		}
		glEnd();
	}
#endif
#endif

#ifndef USE_SHADERS
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
#endif
	
	glDisableClientState(GL_VERTEX_ARRAY);
	glPopMatrix();
	
	chunkData->lastUsed = options->frame;
}


/**
 * Generates the vertex array for all terrain vertices, as well as index arrays
 * for rendering the terrain and a ribbon next to the terrain
 */
bool TerrainNode::chunkDataAvailable(bool force) {
	if (!chunkData)
		chunkData = terrain->getChunkData(key, force);
	if (!surfaceChunk) {
		surfaceChunk = terrain->getSurfaceChunk(key, force);
		if (surfaceChunk)
			surfaceChunk->ref();
	}
	
	return (chunkData && surfaceChunk);
}


void TerrainNode::releaseChildrenChunkData() {
	if (children) {
		for (int i = 0; i < 4; i++) {
			children[i]->releaseChunkData();
		}
	}
}


void TerrainNode::releaseChunkData() {
	if (!hasChunkData)
		return;
	
	releaseChildrenChunkData();
	
	if (chunkData) {
		terrain->releaseChunkData(chunkData);
	}
	if (surfaceChunk) {
		surfaceChunk->unref();
		terrain->releaseSurfaceChunk(surfaceChunk);
	}
	chunkData = 0;
	surfaceChunk = 0;
	
	hasChunkData = false;
}


#ifdef USE_SHADERS
static ShaderProgram *_terrainProgram = 0;

ShaderProgram *TerrainNode::program() {
	if (!_terrainProgram) {
		_terrainProgram = new ShaderProgram();
		_terrainProgram->addShader(new Shader(Shader::FRAGMENT, "data/terrainnode.frag"));
		_terrainProgram->addShader(new Shader(Shader::VERTEX, "data/terrainnode.vert"));
	}
	return _terrainProgram;
}
#endif
