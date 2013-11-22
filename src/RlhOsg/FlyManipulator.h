#ifndef __RLH_OSG_FLYMANIPULATOR_H__
#define __RLH_OSG_FLYMANIPULATOR_H__


#include <osgGA/CameraManipulator>


namespace RlhOsg {


class FlyManipulator : public osgGA::CameraManipulator {
	private:
		osg::Vec3f position;
		osg::Vec3f to;
		osg::Vec3f up;
		osg::Vec2f angle;
		float maxAngleY;
		
		float _speed;
		osg::Vec2f _rotSpeed;

		double lastTime;
		osg::Vec2f lastMousePos;
		
		bool pressedForward;
		bool pressedBack;
		bool pressedStrafeLeft;
		bool pressedStrafeRight;
		bool pressedUp;
		bool pressedDown;
		bool pressedSlowButton;
		
		void moveMouse(const osg::Vec2f &newPos);
		void moveBy(const osg::Vec3f &viewDir);
		bool key(int which, bool down);
		void frame(double thisTime);
		
	protected:
		virtual ~FlyManipulator() {};
		
	public:
		FlyManipulator(float speed, const osg::Vec3f &start = osg::Vec3f(0,0,0), const osg::Vec3f &lookTo = osg::Vec3f(1,0,0));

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
		
		/** Used to update flying speed relative to position */
		struct SpeedUpdater {
			virtual float updateSpeed(const osg::Vec3f &position, float currSpeed) = 0;
		};
		void setSpeedUpdater(SpeedUpdater *updater);
	
	private:
		SpeedUpdater *_speedUpdater;
};


}

#endif /* __RLH_OSG_FLYMANIPULATOR_H__ */

