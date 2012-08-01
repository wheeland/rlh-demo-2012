#include <terrain/terrainnode.h>
#include <util.h>
#include <global.h>

#include <cstdio>
#include <cmath>
#include <GL/gl.h>

	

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

#ifndef USE_SHADERS
	glEnableClientState(GL_NORMAL_ARRAY);
	glNormalPointer(GL_FLOAT, 0, &chunkData->normals[0]);
	
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, surfaceChunk->blendedTexture()->glTexture());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	
	// automatic generation of texture coordinates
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
#endif	// terrain_visualize_normals

	glDisableClientState(GL_NORMAL_ARRAY);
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

