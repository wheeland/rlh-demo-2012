#include <cstdio>
#include <osgViewer/CompositeViewer>
#include <osgViewer/ViewerEventHandlers>
#include <osgViewer/CompositeViewer>
#include <osgGA/GUIEventHandler>
#include <osgGA/TrackballManipulator>
#include <osgDB/ReadFile>
#include <osg/Timer>

#include <terrain/terrain.h>
#include <terrain/osg/drawable.h>
#include <terrain/osg/texture.h>



class TerrainScene : public osg::Geode {
	protected:
		Terrain::Terrain *terrain;
		osg::ref_ptr<Terrain::TerrainDrawable> drawable;
		bool _wireframe;
	
	public:
		TerrainScene() : _wireframe(false), terrain(0) {};
		
		~TerrainScene() {
			removeDrawable(drawable.get());
			drawable = 0;
			delete terrain;
		};
		
		
		
};

static Terrain::HeightMap* createHeightmap() {
    Terrain::HeightMap *hm = Terrain::HeightMap::diamondSquare(1024, SDL_GetTicks(), 600, 1.2);
    hm->scale(0, 1);
    hm->flatten(500,500,200,600);
    hm->scale(-50,250);
    return hm;
}

class EventHandler : public osgGA::GUIEventHandler {
	protected:
		Terrain::TerrainRenderer *renderer;
		bool wireframe;
		int terrainSize;
		
	public:
		EventHandler(Terrain::TerrainRenderer *r) : renderer(r), wireframe(false) {};
		
		virtual bool handle(const osgGA::GUIEventAdapter &ea, osgGA::GUIActionAdapter &aa) {
			if (ea.getEventType() == osgGA::GUIEventAdapter::KEYUP) {
				if (ea.getKey() == 'x') {
					wireframe = !wireframe;
					renderer->setShowWireframe(wireframe);
				}
				return true;
			}
			return false;
		};
};



int main (int argc, char const* argv[])
{
	// set texture manager + shader paths
	Terrain::TextureManager::setTextureManager(new Terrain::OsgTextureManager());
    Terrain::TerrainDrawable::setShaderSource("data/terrain.frag", "data/terrain.vert");
	
	// create terrain + drawawble
    Terrain::Terrain *terrain = new Terrain::Terrain(createHeightmap());
    Terrain::TerrainDrawable *drawable = new Terrain::TerrainDrawable(terrain);
    drawable->getRenderer()->setShowWireframe(false);
    
    osg::Geode *geode = new osg::Geode();
    geode->addDrawable(drawable);
    osg::Group *root = new osg::Group();
    root->addChild(geode);
    
	osgViewer::CompositeViewer viewer;
	viewer.setKeyEventSetsDone(0);
	osgViewer::View* frontView = new osgViewer::View;
	viewer.addView(frontView);
	frontView->setUpViewInWindow(50, 50, 800, 600);
	//frontView->setUpViewOnSingleScreen(0);
	frontView->addEventHandler(new osgViewer::WindowSizeHandler);
    frontView->addEventHandler(new osgViewer::StatsHandler);
	frontView->addEventHandler(new osgViewer::ScreenCaptureHandler);
	frontView->addEventHandler(new EventHandler(drawable->getRenderer()));
	frontView->setCameraManipulator(new osgGA::TrackballManipulator());
	frontView->setSceneData(root);

	while (!viewer.done()) {
		viewer.frame();
	}
	
	root->removeChild(geode);
	delete terrain;

    return 0;
}
