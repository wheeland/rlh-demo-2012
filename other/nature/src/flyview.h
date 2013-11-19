#ifndef __FLYVIEW_H__
#define __FLYVIEW_H__


#include <vec3.h>
#include <view.h>


class FlyView : public View {
public:
	virtual ~FlyView() {};
	
	virtual View *key(int code, bool down);
	virtual void mouseMove(int dx, int dy);
	virtual void render();
	virtual View *time(int t);
	
	void setRotationSpeed(float rs) { rotSpeed = rs * (3.141592f/180.0f/1000.0f); };
	void setMaxAngle(float ma) { maxAngle = ma * 3.141592f / 180.0f; };
	
	const Vec3& getPosition() { return position; };
	Vec3 getDirection() { return to-position; };
	const Vec3& getUp() { return up; };
	
	float speed;
	
protected:
	FlyView(Vec3 pos);
	
	virtual void renderScene() = 0;
	
	int keyForward;
	int keyBack;
	int keyStrafeLeft;
	int keyStrafeRight;
	int keyUp;
	int keyDown;

private:	
	Vec3 position;
	Vec3 to;
	Vec3 up;
	float angleX;
	float angleY;
	float rotSpeed;
	float maxAngle;
	
	bool pressedForward;
	bool pressedBack;
	bool pressedStrafeLeft;
	bool pressedStrafeRight;
	bool pressedUp;
	bool pressedDown;
	
	int totalMouseX;
	int totalMouseY;

	void recomputeVectors(Vec3 relativeMovement = Vec3(0.0f, 0.0f, 0.0f));
};


#endif /* __FLYVIEW_H__ */

