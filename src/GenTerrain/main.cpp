#include <cstdio>

#include <osgViewer/CompositeViewer>
#include <osgViewer/ViewerEventHandlers>
#include <osgViewer/CompositeViewer>
#include <osgDB/ReadFile>
#include <osg/Timer>
#include <osg/Depth>

#include <osgGA/GUIEventHandler>
#include <osgGA/TrackballManipulator>
#include <osgGA/DriveManipulator>
#include <osgGA/FlightManipulator>
#include <osgGA/UFOManipulator>

#include "terrain/terrain.h"
#include "osg/terraindrawable.h"
#include "osg/osgtexture.h"
#include "OsgUtil/FlyManipulator.h"


//
// Encapsulates Terrain/Heightmap/RenderBackend state into own OSG node
// Can be used to build new terrains
//
class TerrainScene : public osg::Geode {
	protected:
		Terrain::Terrain *terrain;
		osg::ref_ptr<Terrain::TerrainDrawable> drawable;
		bool _wireframe;
		osg::ref_ptr<osg::StateSet> waterStateSet;
		float _waterHeight;
	
	// updates time
	class UpdateCallback : public osg::NodeCallback {
		private:
			int startTime;
			osg::ref_ptr<osg::Uniform> timeUniform;
		public:
			UpdateCallback(osg::Uniform *u) : startTime(SDL_GetTicks()), timeUniform(u) {};
			virtual void operator() (osg::Node *node, osg::NodeVisitor *nv) {
				timeUniform->set((SDL_GetTicks()-startTime)/1000.0f);
			};
	};
	
	public:
		TerrainScene(int size, float h, int seed = SDL_GetTicks()) {
			Terrain::HeightMap *hm;
			
			// create heightmap
			printf("Creating new terrain(%dx%d): seed=%d ... ", size, size, seed); fflush(stdout);
			printf("diamonSquare() ... "); fflush(stdout);
			hm = Terrain::HeightMap::diamondSquare(size, seed, size/2.0, h);
			printf("scale(0,1) ... "); fflush(stdout);
			hm->scale(1,3.5);
			printf("flatten() ... "); fflush(stdout);
			hm->flatten(size/2,size/2,size*0.2,size*0.5);
			printf("scale(0,%d) ... ", (int)(size/8.0*h*h)); fflush(stdout);
			hm->scale(-size/18.0*h,size/9.0*h);
			printf("blur() ... "); fflush(stdout);
//			hm->blur(5);
//			hm->blur(10);
			printf("done!\n");
			
			// create terrain + drawable
			terrain = new Terrain::Terrain(hm, size/1500.0f);
			terrain->erode(2);
			drawable = new Terrain::TerrainDrawable(terrain);
			setWireframe(false);
			
			// create geometry
			osg::Geometry *geom = new osg::Geometry();
			osg::Vec3Array *vertices = new osg::Vec3Array();
			vertices->push_back(osg::Vec3f(-size*4, -size*4, 0));
			vertices->push_back(osg::Vec3f(5*size, -size*4, 0));
			vertices->push_back(osg::Vec3f(5*size, 5*size, 0));
			vertices->push_back(osg::Vec3f(-size*4, 5*size, 0));
			geom->setVertexArray(vertices);
			geom->addPrimitiveSet(new osg::DrawArrays(GL_QUADS, 0, 4));
			waterStateSet = geom->getOrCreateStateSet();
			waterStateSet->setAttributeAndModes(new osg::Depth());
			
			// water shaders
			osg::Program *waterProgram = new osg::Program();
			waterProgram->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, "data/GenTerrain/water.vert"));
			waterProgram->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, "data/GenTerrain/water.frag"));
			waterStateSet->setAttributeAndModes(waterProgram);
			
			// water uniforms
			setWaterHeight(0.0f);
			waterStateSet->getOrCreateUniform("center", osg::Uniform::FLOAT_VEC2)->set(osg::Vec2f(size/2,size/2));
			waterStateSet->getOrCreateUniform("radius", osg::Uniform::FLOAT)->set(size*20.0f);
			setUpdateCallback(new UpdateCallback(waterStateSet->getOrCreateUniform("time", osg::Uniform::FLOAT)));
			
			addDrawable(drawable);
			addDrawable(geom);
		}
		
		~TerrainScene() {
			printf("~TerrainScene\n");
			drawable = 0;
		};
		
		bool wireframe() const { return _wireframe; };
		bool setWireframe(bool w) { drawable->getRenderer()->setShowWireframe(_wireframe = w); return w; };
		
		float waterHeight() const { return _waterHeight; };
		void setWaterHeight(float h) { 
			waterStateSet->getOrCreateUniform("waterHeight", osg::Uniform::FLOAT)->set(_waterHeight = h);
		};
		
		float mulTerrainHeight(float fac) {
			return drawable->getRenderer()->setHeightFactor(drawable->getRenderer()->heightFactor() * fac);
		};
		
		float setLcs(float lcs) {
			drawable->getRenderer()->setLowestChunkSize(lcs * Terrain::GeometryChunk::SIZE);
			return lcs;
		};
		
		float height(float x, float y) {
			return terrain->getHeightMap()->heightAt(x, y);
		}
};




class EventHandler : public osgGA::GUIEventHandler {
	protected:
		osg::ref_ptr<osg::Group> root;
		osg::ref_ptr<TerrainScene> currScene;
		int size;
		float h;
		float lowestChunkSize;
		float waterHeight;
		FlyManipulator *fm;
		
		struct SpeedUpdater : public FlyManipulator::SpeedUpdater {
			EventHandler *handler;
			
			virtual float updateSpeed(const osg::Vec3f &position, float currSpeed) {
				float h = handler->currScene->height(position.x(), position.y());
				float relH = position.z() - h;
				return 1.0 + relH / handler->size * 60;
			}
		};
		
		SpeedUpdater _updater;
		
	public:
		EventHandler(osg::Group *r, TerrainScene *s, FlyManipulator *m)
			: root(r)
			, currScene(s)
			, size(256)
			, h(1.0)
			, lowestChunkSize(1.0f)
			, fm(m)
			, waterHeight(currScene->waterHeight())
		{
			_updater.handler = this;
			fm->setSpeedUpdater(&_updater);
		};
		
		virtual bool handle(const osgGA::GUIEventAdapter &ea, osgGA::GUIActionAdapter &aa) {
			if (ea.getEventType() != osgGA::GUIEventAdapter::KEYUP)
				return false;
			
			switch (ea.getKey()) {
				case 'x': currScene->setWireframe(!currScene->wireframe()); break;
				case '+': printf("Terrain Size: %d\n", size *= 2); break;
				case '-': printf("Terrain Size: %d\n", size /= 2); break;
				case 'o': currScene->setWaterHeight(waterHeight += size/1500.0); break;
				case 'l': currScene->setWaterHeight(waterHeight -= size/1500.0); break;
				case 'i': printf("h = %g\n", h += 0.1); break;
				case 'k': printf("h = %g\n", h -= 0.1); break;
				case 'u': printf("heightfactor = %g\n", currScene->mulTerrainHeight(1.05)); break;
				case 'j': printf("heightfactor = %g\n", currScene->mulTerrainHeight(1/1.05)); break;
				case 'z': printf("lcs = %g\n", currScene->setLcs(lowestChunkSize /= 2)); break;
				case 'h': printf("lcs = %g\n", currScene->setLcs(lowestChunkSize *= 2)); break;
				case 'n': 
					{
						root->removeChild(currScene.get());
						currScene = new TerrainScene(size, h);
						currScene->setLcs(lowestChunkSize);
						currScene->setWaterHeight(waterHeight);
						root->addChild(currScene.get());
						fm->setSpeed(size/5.0);
						break;
					}
				default: return false;
			}
			
			return true;
		};
};



int main (int argc, char const* argv[])
{
	SDL_Init(0);
	
	// set texture manager + shader paths
	TextureManager::setTextureManager(new OsgTextureManager());
    Terrain::TerrainDrawable::setShaderSource("data/GenTerrain/terrain.frag", "data/GenTerrain/terrain.vert");
	
	// create terrain scene
	TerrainScene *ts = new TerrainScene(256, 1.0);
    osg::Group *root = new osg::Group();
    root->addChild(ts);
    
	osgViewer::CompositeViewer viewer;
	viewer.setKeyEventSetsDone(0);
	osgViewer::View* frontView = new osgViewer::View;
	viewer.addView(frontView);
	frontView->setUpViewInWindow(50, 50, 800, 600);
	frontView->addEventHandler(new osgViewer::WindowSizeHandler);
    frontView->addEventHandler(new osgViewer::StatsHandler);
	frontView->addEventHandler(new osgViewer::ScreenCaptureHandler);

	FlyManipulator *fm = new FlyManipulator(20, osg::Vec3f(0, 0, 128));
	frontView->setCameraManipulator(fm);
	
	// set terrain data
	frontView->addEventHandler(new EventHandler(root, ts, fm));
	frontView->setSceneData(root);

	while (!viewer.done()) {
		viewer.frame();
	}
	
    return 0;
}
