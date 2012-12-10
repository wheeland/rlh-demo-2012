#ifndef __RLH_OSG_FLYMANIPULATOR_H__
#define __RLH_OSG_FLYMANIPULATOR_H__


#include <osgGA/CameraManipulator>


class FlyManipulator : public osgGA::CameraManipulator {
	private:
		osg::Vec3f position;
		osg::Vec3f to;
		osg::Vec3f up;
		float angleX;
		float angleY;
		float maxAngleY;
		
		float _speed;
		float _rotSpeed;

		double lastTime;
		float lastMouseX;
		float lastMouseY;
		
		bool pressedForward;
		bool pressedBack;
		bool pressedStrafeLeft;
		bool pressedStrafeRight;
		bool pressedUp;
		bool pressedDown;
		
		void moveMouse(float dx, float dy);
		void moveBy(const osg::Vec3f &viewDir);
		bool key(int which, bool down);
		void frame(double thisTime);
		
	protected:
		virtual ~FlyManipulator() {};
		
	public:
		FlyManipulator(float speed);

		virtual const char* className() const { return "FlyManipulator"; }

		/** set the position of the matrix manipulator using a 4x4 Matrix.*/
		virtual void setByMatrix(const osg::Matrixd& matrix);

		/** set the position of the matrix manipulator using a 4x4 Matrix.*/
		virtual void setByInverseMatrix(const osg::Matrixd& matrix) { setByMatrix(osg::Matrixd::inverse(matrix)); }

		/** get the position of the manipulator as 4x4 Matrix.*/
		virtual osg::Matrixd getMatrix() const;

		/** get the position of the manipulator as a inverse matrix of the manipulator, typically used as a model view matrix.*/
		virtual osg::Matrixd getInverseMatrix() const;

		virtual bool handle(const osgGA::GUIEventAdapter& ea,osgGA::GUIActionAdapter& us);
		
		float speed() const { return _speed; };
		void setSpeed(float s) { _speed = s; };
};


#endif /* __RLH_OSG_FLYMANIPULATOR_H__ */

