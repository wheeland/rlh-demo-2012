#include "terrainnode.h"
#include "random.h"

#include <cstdio>
#include <cmath>
#include <GL/gl.h>


/*
class TerrainData {
	std::vector<float> heights;
	std::vector<float> vertices;
	std::vector<unsigned short> indices;
};
*/


TerrainNode::TerrainNode(unsigned int s, float terrainSize) {
	parent = 0;
	seed = s;
	level = 0;
	x = 0;
	y = 0;
	size = terrainSize;
	
	Random random(seed);
	heights[0] = 0.0f;
	heights[1] = 0.0f;
	heights[2] = 0.0f;
	heights[3] = 0.0f;
	heights[4] = random.getFloat(size/6, size/3);
	
	terrainData = 0;
	children = 0;
}

	
TerrainNode::TerrainNode(TerrainNode *p, unsigned int s, int which, float h0, float h1, float h2, float h3) {
	parent = p;
	seed = s;
	level = parent->level+1;
	
	x = parent->x;
	y = parent->y;
	size = parent->size / 2;

	if (which % 2 == 1)
		x += size;
	if (which / 2 == 1)
		y += size;

	// copmute height value of the center
	Random random(seed);
	heights[0] = h0;
	heights[1] = h1;
	heights[2] = h2;
	heights[3] = h3;
	heights[4] = (h0+h1+h2+h3) / 4.0f + random.getFloat(-size/10, size/20);
	
	terrainData = 0;
	children = 0;
}


int TerrainNode::render(Vec3 &eyePos) {
	float dist = (eyePos - Vec3(x+size/2, y+size/2, heights[4])).length();
	float ratio = 10*size/(dist+0.0001f);
	
	if (ratio > level) {
		createChildren();
		int count = 0;
		for (int i = 0; i < 4; i++)
			count += children[i]->render(eyePos);
		return count;
	}
	else {
		renderTerrainData();
		return 5;
	}
}


static void setColor(float val) {
	val = 0.4 + val/1000;
	if (val > 1)
		val = 1;
	if (val < 0)
		val = 0;
	glColor3f(val, val, val);
}

void TerrainNode::renderTerrainData() {
	glBegin(GL_TRIANGLE_FAN);
		setColor(heights[4]); glVertex3f(x+size/2, y+size/2, heights[4]);
		setColor(heights[0]); glVertex3f(x, y, heights[0]);
		setColor(heights[1]); glVertex3f(x+size, y, heights[1]);
		setColor(heights[3]); glVertex3f(x+size, y+size, heights[3]);
		setColor(heights[2]); glVertex3f(x, y+size, heights[2]);
		setColor(heights[0]); glVertex3f(x, y, heights[0]);
	glEnd();

	glTranslatef(0, 0, 0.01);
	glColor3f(1, 1, 1);
	glBegin(GL_LINE_STRIP);
		glVertex3f(x, y, heights[0]);
		glVertex3f(x+size, y, heights[1]);
		glVertex3f(x+size, y+size, heights[3]);
		glVertex3f(x, y+size, heights[2]);
		glVertex3f(x, y, heights[0]);
		glVertex3f(x+size/2, y+size/2, heights[4]);
		glVertex3f(x+size, y, heights[1]);
	glEnd();
	glBegin(GL_LINE_STRIP);
		glVertex3f(x, y+size, heights[2]);
		glVertex3f(x+size/2, y+size/2, heights[4]);
		glVertex3f(x+size, y+size, heights[3]);
	glEnd();
	glTranslatef(0, 0, -0.01);

}


void TerrainNode::generateTerrainData() {
	if (terrainData != 0)
		return;
	
	terrainData = new TerrainData();
}


void TerrainNode::createChildren() {
	if (children != 0)
		return;
	
	Random random(seed);
	random.skip(1);
	float h01 = getHeightAverage(0, 1);
	float h02 = getHeightAverage(0, 2);
	float h13 = getHeightAverage(1, 3);
	float h23 = getHeightAverage(2, 3);
	
	children = new TerrainNode*[4];
	children[0] = new TerrainNode(this, random.getInt(), 0, heights[0], h01, h02, heights[4]);
	children[1] = new TerrainNode(this, random.getInt(), 1, h01, heights[1], heights[4], h13);
	children[2] = new TerrainNode(this, random.getInt(), 2, h02, heights[4], heights[2], h23);
	children[3] = new TerrainNode(this, random.getInt(), 3, heights[4], h13, h23, heights[3]);
}


