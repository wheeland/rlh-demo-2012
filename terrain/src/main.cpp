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


class MyDrawable : public osg::Drawable {
	private:
		float size;
		osg::ref_ptr<osg::Texture2D> tex;
		osg::Timer timer;
		
	public:
		MyDrawable() {
			size = 1024;
			setUseDisplayList(false);
			
			tex = new osg::Texture2D(osgDB::readImageFile("data/rock.jpg"));
			tex->setWrap(osg::Texture::WRAP_S, osg::Texture::REPEAT);
			tex->setWrap(osg::Texture::WRAP_T, osg::Texture::REPEAT);
//			getOrCreateStateSet()->setTextureAttributeAndModes(0, tex);
			
			osg::Program *program = new osg::Program();
			program->addShader(osg::Shader::readShaderFile(osg::Shader::VERTEX, "data/q.vert"));
			program->addShader(osg::Shader::readShaderFile(osg::Shader::FRAGMENT, "data/q.frag"));
			getOrCreateStateSet()->setAttributeAndModes(program);
			
			getOrCreateStateSet()->getOrCreateUniform("texx", osg::Uniform::SAMPLER_2D);
			getOrCreateStateSet()->getOrCreateUniform("offset", osg::Uniform::FLOAT_VEC2);
			
		};
		
		~MyDrawable() {};
		
		virtual void drawImplementation(osg::RenderInfo &renderInfo) const {
			osg::State &state = *renderInfo.getState();
			float t = timer.time_m() / 1000.0f;
			GLint loc = 0, loc2 = 0;
			
			// appply sampler uniform
			loc = state.getUniformLocation("texx");
			osg::GL2Extensions::Get(state.getContextID(),true)->glUniform1i(loc, 0);

			// appply other uniform
			loc2 = state.getUniformLocation("offset");
			osg::GL2Extensions::Get(state.getContextID(),true)->glUniform2f(loc2, t, t);
			printf("loc=%d loc2=%d\n", loc, loc2);
			
			// assign texture
			state.applyTextureAttribute(0, tex.get());
			
			// draw
			glBegin(GL_QUADS);
			glVertex2f(-size/2, -size/2);
			glVertex2f(-size/2, size/2);
			glVertex2f(size/2, size/2);
			glVertex2f(size/2, -size/2);
			glEnd();
		};
		
		virtual osg::Object *cloneType() const { return new MyDrawable(); };
		virtual osg::Object *clone(const osg::CopyOp& copyop) const { return new MyDrawable(); };
		virtual bool isSameKindAs(const osg::Object* obj) const { return dynamic_cast<const MyDrawable*>(obj) != NULL; };
		virtual const char* className() const { return "MyDrawable"; };
		virtual osg::BoundingBox computeBound() const { return osg::BoundingBox(-size/2,-size/2,0,size/2,size/2,0); };
};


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
//    geode->addDrawable(new MyDrawable());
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
