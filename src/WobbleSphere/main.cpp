#include <cstdio>
#include <iostream>
#include <osgViewer/CompositeViewer>
#include <osgViewer/ViewerEventHandlers>
#include <osgViewer/CompositeViewer>
#include <osgGA/GUIEventHandler>
#include <osgGA/TrackballManipulator>
#include <osg/ShapeDrawable>
#include <osg/Program>
#include <SDL/SDL.h>


using namespace osg;


int main (int argc, char const* argv[])
{
    // create scene
    Geode *geode = new Geode();
    TessellationHints *th = new TessellationHints();
    th->setTessellationMode(TessellationHints::USE_TARGET_NUM_FACES);
    th->setDetailRatio(5.0);
    ShapeDrawable *sd = new ShapeDrawable(new Sphere(Vec3(0, 0, 0), 1), th);
    geode->addDrawable(sd);
    
    std::string shaderDir = "data/WobbleShaders/";
    std::string shaderName = "wobble";

    // check args
    if (argc > 1)
    	shaderName = argv[1];
    
    std::cout << "Using " << shaderDir << shaderName << ".*\n";
    
    // create shader
    Program *program = new Program();
    program->addShader(Shader::readShaderFile(Shader::VERTEX, shaderDir + shaderName + ".vert"));
    program->addShader(Shader::readShaderFile(Shader::FRAGMENT, shaderDir + shaderName + ".frag"));
    geode->getOrCreateStateSet()->setAttributeAndModes(program);
    
    // set uniforms
    StateSet *ss = geode->getOrCreateStateSet();
    ss->getOrCreateUniform("ambientColor", Uniform::FLOAT_VEC3)->set(Vec3f(0.0, 0.05, 0.15));
    ss->getOrCreateUniform("diffuseColor", Uniform::FLOAT_VEC3)->set(Vec3f(0.4, 0.6, 0.7));
    ss->getOrCreateUniform("specularColor", Uniform::FLOAT_VEC3)->set(Vec3f(0.5, 0.75, 0.9));
    ss->getOrCreateUniform("shininess", Uniform::FLOAT)->set(15.0f);
    
    ss->getOrCreateUniform("minRadius", Uniform::FLOAT)->set(0.7f);
    ss->getOrCreateUniform("maxRadius", Uniform::FLOAT)->set(1.0f);
    
    Group *root = new Group();
    root->addChild(geode);
    
	osgViewer::CompositeViewer viewer;
	viewer.setKeyEventSetsDone(0);
	osgViewer::View* frontView = new osgViewer::View;
	viewer.addView(frontView);
	frontView->setUpViewInWindow(50, 50, 800, 600);
	frontView->addEventHandler(new osgViewer::WindowSizeHandler);
    frontView->addEventHandler(new osgViewer::StatsHandler);
	frontView->addEventHandler(new osgViewer::ScreenCaptureHandler);
	frontView->setCameraManipulator(new osgGA::TrackballManipulator());
	frontView->setSceneData(root);
	
	int startTicks = SDL_GetTicks();
	while (!viewer.done()) {
		Vec3 from, to, up;
		frontView->getCamera()->getViewMatrix().getLookAt(from, to, up);
		ss->getOrCreateUniform("cameraPosition", Uniform::FLOAT_VEC3)->set(Vec3f(from));
		ss->getOrCreateUniform("cameraUp", Uniform::FLOAT_VEC3)->set(Vec3f(up));
		
		int ticks = SDL_GetTicks() - startTicks;
		ss->getOrCreateUniform("tickCount", Uniform::INT)->set(ticks);
		viewer.frame();
	}

    return 0;
}
