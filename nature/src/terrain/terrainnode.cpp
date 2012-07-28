#include "terrainnode.h"
#include "random.h"
#include "util.h"

#include <cstdio>
#include <cmath>
#include <GL/gl.h>


TerrainNode::TerrainNode(Terrain *t) 
	: parent(0), terrain(t), level(0), x(0), y(0), chunkData(0), children(0),
	  hasChunkData(false)
{
	while ((ChunkData::CHUNK_SIZE << level) < t->getSize())
		level++;
}

	
TerrainNode::TerrainNode(TerrainNode *parent, Noise *noise, int x, int y)
	: parent(parent), terrain(parent->terrain), level(parent->level-1), x(x), y(y),
	  chunkData(0), children(0), hasChunkData(false)
{
}


TerrainNode::~TerrainNode() {
	releaseChunkData();
	
	if (children) {
		for (int i = 0; i < 4; i++)
			delete children[i];
		delete[] children;
	}
}


int TerrainNode::getSizeForLevel(int level) {
	return (level >= 0)
		? (ChunkData::CHUNK_SIZE << level)
		: (ChunkData::CHUNK_SIZE >> (-level));	
}


float TerrainNode::getDistance(Vec3 &pos) {
	int size = getSizeForLevel(level);
	float nearx = fbound(x, pos.x, x+size);
	float neary = fbound(y, pos.y, y+size);
	float nearz = terrain->heightAt(nearx, neary);
	return (Vec3(nearx, neary, nearz) - pos).length();
}


int TerrainNode::render(TerrainRenderOptions *options) {
	float dist = getDistance(options->eyePos);
	
	// every call to render() will result in this node or some of its descendants
	// to have ChunkData
	hasChunkData = true;
	
	bool renderChildren = (level != 0) && ((1 << level) > options->threshold * dist);
	
	if (renderChildren) {
		// dont render the terrain directly, but let child nodes do this
		// create children first:
		if (children == 0) {
			children = new TerrainNode*[4];
			int subSize = getSizeForLevel(level-1);
			
			children[0] = new TerrainNode(this, 0, x, y);
			children[1] = new TerrainNode(this, 0, x+subSize, y);
			children[2] = new TerrainNode(this, 0, x, y+subSize);
			children[3] = new TerrainNode(this, 0, x+subSize, y+subSize);
		}
		
		// see if all children may have their ChunkData's already (because 
		// they were still cached in the Terrain)
		for (int i = 0; i < 4; i++)
			if (!children[i]->chunkDataAvailable())
				goto renderThisChunk;
		
		// if the children do so, render the child nodes
		int count = 0;
		for (int i = 0; i < 4; i++)
			count += children[i]->render(options);
		
		return count;
	}
	
renderThisChunk:
	// render chunk - may it be because we dont need to render in higher detail,
	// or because the children don't yet have their ChunkNodes.
	// if we ourself dont have our ChunkData yet, we must wait for it.
	if (!chunkDataAvailable())
		chunkData = terrain->getChunkData(x, y, level);
	renderChunkData(options);
	
	// if we have children which should not be rendered, free their chunk data
	if (!renderChildren)
		releaseChildrenChunkData();
	
	return 32*32*2;
}


void TerrainNode::renderChunkData(TerrainRenderOptions *options) {
	glPushMatrix();
	glTranslatef(x, y, 0);
	glScalef(1 << level, 1 << level, 1);
	
#if TERRAIN_USE_TEXTURES
	// enable tex coord generation
	float factor = pow(2, level);
	float totalfac = 0.005;
	float planeX[] = {factor*totalfac, 0, 0, x*totalfac};
	float planeY[] = {0, factor*totalfac, 0, y*totalfac};
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_TEXTURE_GEN_S);
	glEnable(GL_TEXTURE_GEN_T);
	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	glTexGenfv(GL_S, GL_OBJECT_PLANE, planeX);
	glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	glTexGenfv(GL_T, GL_OBJECT_PLANE, planeY);
#else
	float color[] = {1.0f, 1.0f, 1.0f, 1.0f};
	glColor3f(1, 1, 1);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_LIGHTING);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, color);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, color);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, color);
#endif

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, &chunkData->vertices[0]);

#ifndef USE_SHADERS
	glEnableClientState(GL_NORMAL_ARRAY);
	glNormalPointer(GL_FLOAT, 0, &chunkData->normals[0]);
#endif
	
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

#ifndef USE_SHADERS
	if (options->showNormals) {
		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		glColor3f(1, 0, 0);
		glBegin(GL_LINES);
		for (int i = 0; i < (ChunkData::CHUNK_SIZE+1)*(ChunkData::CHUNK_SIZE+1); i++) {
			const float *start = &chunkData->vertices[3*i];
			const float *normal = &chunkData->normals[3*i];
			glVertex3fv(start);
			glVertex3f(start[0]+normal[0], start[1]+normal[1], start[2]+normal[2]*(1 << level));
		}
		glEnd();
	}
	
	glDisableClientState(GL_NORMAL_ARRAY);
#endif
	
	glDisableClientState(GL_VERTEX_ARRAY);
	glPopMatrix();
	
	chunkData->lastUsed = options->frame;
}


/**
 * Generates the vertex array for all terrain vertices, as well as index arrays
 * for rendering the terrain and a ribbon next to the terrain
 */
bool TerrainNode::chunkDataAvailable() {
	if (chunkData != 0)
		return true;
	
	return ((chunkData = terrain->tryGetChunkData(x, y, level)) != 0);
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
	chunkData = 0;
	
	hasChunkData = false;
}


void TerrainNode::createChildren() {
	if (children != 0)
		return;
	
	children = new TerrainNode*[4];
	int subSize = getSizeForLevel(level-1);
			
	children[0] = new TerrainNode(this, 0, x, y);
	children[1] = new TerrainNode(this, 0, x+subSize, y);
	children[2] = new TerrainNode(this, 0, x, y+subSize);
	children[3] = new TerrainNode(this, 0, x+subSize, y+subSize);
}


