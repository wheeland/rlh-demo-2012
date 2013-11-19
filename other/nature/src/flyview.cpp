#include <flyview.h>

#ifdef WIN32
#include <windows.h>
#endif

#include <GL/glew.h>
#include <GL/gl.h>
#include <SDL/SDL.h>

#include <cmath>


FlyView::FlyView(Vec3 pos) {
	keyForward = SDLK_w;
	keyBack = SDLK_s;
	keyStrafeLeft = SDLK_a;
	keyStrafeRight = SDLK_d;
	keyUp = SDLK_SPACE;
	keyDown = SDLK_LSHIFT;
	
	pressedForward = false;
	pressedBack = false;
	pressedStrafeLeft = false;
	pressedStrafeRight = false;
	pressedUp = false;
	pressedDown = false;
	
	speed = 10.0f;
	position = pos;
	angleX = 0.0f;
	angleY = 0.0f;
	totalMouseX = 0;
	totalMouseY = 0;
	setRotationSpeed(100);
	setMaxAngle(89);
}


View *FlyView::key(int code, bool down) {
#define CHECK_KEY_PRESS(n) if (code == key##n) pressed##n = down
	CHECK_KEY_PRESS(Forward);
	CHECK_KEY_PRESS(Back);
	CHECK_KEY_PRESS(StrafeLeft);
	CHECK_KEY_PRESS(StrafeRight);
	CHECK_KEY_PRESS(Up);
	CHECK_KEY_PRESS(Down);
#undef CHECK_KEY_PRESS

	return this;
}


void FlyView::render() {
	gluLookAt(
		position.x, position.y, position.z, 
		to.x, to.y, to.z,
		up.x, up.y, up.z);
	renderScene();
}


View *FlyView::time(int t) {
	if (totalMouseX != 0) {
		angleX += totalMouseX * rotSpeed;
		totalMouseX = 0;
	}
		
	if (totalMouseY != 0) {
		angleY -= totalMouseY * rotSpeed;
		if (angleY < -maxAngle)
			angleY = -maxAngle;
		if (angleY > maxAngle)
			angleY = maxAngle;
		totalMouseY = 0;
	}
	
	// adjust position
	Vec3 move;
	float len = speed/1000.0f*t;
	if (pressedForward) move.y += len;
	if (pressedBack) move.y -= len;
	if (pressedStrafeLeft) move.x -= len;
	if (pressedStrafeRight) move.x += len;
	if (pressedUp) move.z += len;
	if (pressedDown) move.z -= len;
	
	recomputeVectors(move);
	
	return this;
}


void FlyView::recomputeVectors(Vec3 relativeMovement) {
	// adjust position
	Vec3 horDir = Vec3(sin(angleX), cos(angleX), 0);
	Vec3 lookDir = (horDir * cos(angleY)) + Vec3(0, 0, sin(angleY));
	up = -horDir * sin(angleY) + Vec3(0, 0, cos(angleY));
	Vec3 right = lookDir ^ up;
	
	position += lookDir * relativeMovement.y;
	position += right * relativeMovement.x;
	position += up * relativeMovement.z;
	
	to = position + lookDir;
}


void FlyView::mouseMove(int dx, int dy) {
	totalMouseX += dx;
	totalMouseY += dy;
}
