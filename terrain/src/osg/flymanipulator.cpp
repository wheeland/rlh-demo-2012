#include "flymanipulator.h"

#include <cstdio>


FlyManipulator::FlyManipulator(float speed)
	: position(0, 0, 0)
	, to(1, 0, 0)
	, up(0, 0, 1)
	, angleX(0)
	, angleY(0)
	, maxAngleY(89/360.0f * (2.0f*3.141592f))
	, _speed(speed)
	, _rotSpeed(0.006f)
	, lastTime(-1.0)
	, pressedForward(false)
	, pressedBack(false)
	, pressedStrafeLeft(false)
	, pressedStrafeRight(false)
	, pressedUp(false)
	, pressedDown(false)
{
}


void FlyManipulator::setByMatrix(const osg::Matrixd& matrix) {
}


osg::Matrixd FlyManipulator::getMatrix() const {
	return osg::Matrixd::inverse(osg::Matrixd::lookAt(position, to, up));
}


osg::Matrixd FlyManipulator::getInverseMatrix() const {
	return osg::Matrixd::lookAt(position, to, up);
}


void FlyManipulator::moveBy(const osg::Vec3f &viewDir) {
	osg::Vec3f lookDir = to - position;
	lookDir.normalize();
	
	osg::Vec3f rightDir = lookDir ^ up;
	rightDir.normalize();
	
	osg::Vec3f delta = lookDir*viewDir.x() + rightDir*viewDir.y() + up*viewDir.z();
	
	position += delta;
	to += delta;
}


void FlyManipulator::moveMouse(float destX, float destY) {
	float dx = destX - lastMouseX;
	float dy = destY - lastMouseY;
	lastMouseX = destX;
	lastMouseY = destY;
	
	angleX += dx * _rotSpeed;
	angleY += dy * _rotSpeed;
	
	if (angleY < -maxAngleY)
		angleY = -maxAngleY;
	if (angleY > maxAngleY)
		angleY = maxAngleY;
	
	// adjust position
	osg::Vec3f horDir = osg::Vec3f(sin(angleX), cos(angleX), 0);
	osg::Vec3f lookDir = (horDir * cos(angleY)) + osg::Vec3f(0, 0, sin(angleY));
	up = -horDir * sin(angleY) + osg::Vec3f(0, 0, cos(angleY));
	to = position + lookDir;
}


bool FlyManipulator::key(int which, bool down) {
	switch (which) {
		case osgGA::GUIEventAdapter::KEY_Up: pressedForward = down; break;
		case osgGA::GUIEventAdapter::KEY_Down: pressedBack = down; break;
		case osgGA::GUIEventAdapter::KEY_Left: pressedStrafeLeft = down; break;
		case osgGA::GUIEventAdapter::KEY_Right: pressedStrafeRight = down; break;
		case osgGA::GUIEventAdapter::KEY_Shift_R: pressedUp = down; break;
		case osgGA::GUIEventAdapter::KEY_Control_R: pressedDown = down; break;
		default: return false;
	}
	return true;
}


void FlyManipulator::frame(double thisTime) {
	if (lastTime == -1.0) {
		lastTime = thisTime;
		return;
	}
	
	double deltaTime = thisTime - lastTime;
	lastTime = thisTime;
	
	float dx = 0, dy = 0, dz = 0;
	
	if (pressedForward) dx += 1.0f;
	if (pressedBack) dx -= 1.0f;
	if (pressedStrafeLeft) dy -= 1.0f;
	if (pressedStrafeRight) dy += 1.0f;
	if (pressedDown) dz -= 1.0f;
	if (pressedUp) dz += 1.0f;
	
	moveBy(osg::Vec3f(dx, dy, dz) * deltaTime * _speed);
}


bool FlyManipulator::handle(const osgGA::GUIEventAdapter& ea,osgGA::GUIActionAdapter& us) {
	switch (ea.getEventType())
	{
		case (osgGA::GUIEventAdapter::KEYUP):
			return key(ea.getKey(), false);
			
		case (osgGA::GUIEventAdapter::KEYDOWN):
			return key(ea.getKey(), true);

		case (osgGA::GUIEventAdapter::FRAME):
			frame(ea.time());
			return true;
		
		case (osgGA::GUIEventAdapter::MOVE):
			moveMouse(ea.getX(), ea.getY());
			return true;

		default:
			return false;
	}
}
