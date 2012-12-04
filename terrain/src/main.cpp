#include <cstdio>
#include <osgViewer/CompositeViewer>
#include <osgViewer/ViewerEventHandlers>
#include <osgViewer/CompositeViewer>
#include <osgGA/GUIEventHandler>
#include <osgGA/TrackballManipulator>
#include <osgDB/ReadFile>

#include <terrain/terrain.h>
#include <terrain/osg/drawable.h>
#include <terrain/osg/texture.h>


osg::Geometry *createQuad(float size) {
	osg::Geometry *g = new osg::Geometry();
	
	osg::Vec3Array *verts = new osg::Vec3Array();
	verts->push_back(osg::Vec3(-size/2, -size/2, 0));
	verts->push_back(osg::Vec3(size/2, -size/2, 0));
	verts->push_back(osg::Vec3(size/2, size/2, 0));
	verts->push_back(osg::Vec3(-size/2, size/2, 0));
	g->setVertexArray(verts);
	
	osg::Vec4Array *cols = new osg::Vec4Array();
	for (int i = 0; i < 4; i++) cols->push_back(osg::Vec4f(1,0,0,1));
	g->setColorArray(cols);
	
	g->addPrimitiveSet(new osg::DrawArrays(GL_QUADS, 0, 4));
	return g;
}


int main (int argc, char const* argv[])
{
	// set texture manager + shader paths
	Terrain::TextureManager::setTextureManager(new Terrain::OsgTextureManager());
    Terrain::TerrainDrawable::setShaderSource("data/terrain.frag", "data/terrain.vert");
	
    // create terrain
    Terrain::HeightMap *hm = Terrain::HeightMap::diamondSquare(1024, SDL_GetTicks(), 600, 1.2);
    hm->scale(0, 1);
    hm->flatten(500,500,200,600);
    hm->scale(-50,250);
    
    Terrain::Terrain *terrain = new Terrain::Terrain(hm);

    Terrain::TerrainDrawable *drawable = new Terrain::TerrainDrawable(terrain);
    drawable->getRenderer()->setShowWireframe(false);
    
    osg::Geode *geode = new osg::Geode();
    geode->addDrawable(drawable);
//    geode->addDrawable(createQuad(1024));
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
	frontView->setCameraManipulator(new osgGA::TrackballManipulator());
	frontView->setSceneData(root);

	while (!viewer.done()) {
		viewer.frame();
	}

    return 0;
}
