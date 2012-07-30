#include <terrain/terrainnode.h>
#include <util.h>
#include <global.h>

#include <cstdio>
#include <cmath>
#include <GL/gl.h>

	

TerrainNode::TerrainNode(Terrain *t, const ChunkKey &chunkKey)
	: terrain(t), key(chunkKey), totalSize(t->size() >> chunkKey.level),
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


float TerrainNode::getDistance(Vec3 &pos) {
	float hs = totalSize / 2.0f;
	float nearx = fbound(key.middleX-hs, pos.x, key.middleX+hs);
	float neary = fbound(key.middleY-hs, pos.y, key.middleY+hs);
	float nearz = terrain->heightAt(nearx, neary);
	return (Vec3(nearx, neary, nearz) - pos).length();
}


int TerrainNode::render(TerrainRenderOptions *options) {
	// every call to render() will result in this node or some of its descendants
	// to have ChunkData
	hasChunkData = true;

	int count = 0;
	float dist = getDistance(options->eyePos);	
	float detail = totalSize / (dist * ChunkData::CHUNK_SIZE);
	
	bool renderChildren = (totalSize != ChunkData::CHUNK_SIZE) 
							&& (detail > options->threshold);
	
	if (!renderChildren)
		goto renderThisChunk;
	
	// dont render the terrain directly, but let child nodes do this.
	// create children first if necessary:
	if (children == 0) {
		children = new TerrainNode*[4];

		for (int i = 0; i < 4; i++)
			children[i] = new TerrainNode(terrain, key.childKey(i, totalSize));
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
	if (!chunkData)
		chunkData = terrain->getChunkData(key, true);
	renderChunkData(options);
	
	// if we have children which should not be rendered, free their chunk data
	if (!renderChildren)
		releaseChildrenChunkData();
	
	return 32*32*2;
}


void TerrainNode::renderChunkData(TerrainRenderOptions *options) {
	glPushMatrix();
	glTranslatef(key.middleX-totalSize/2, key.middleY-totalSize/2, 0);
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
#ifdef TERRAIN_VISUALIZE_NORMALS
	// we can only do this without shaders, because with them we wont have the
	// normals array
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
	
	glDisableClientState(GL_NORMAL_ARRAY);
#endif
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
	
	return ((chunkData = terrain->getChunkData(key, false)) != 0);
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

