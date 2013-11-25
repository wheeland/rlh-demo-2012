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

#include "NoiseIsland.h"
#include "HeightMapDrawable.h"
#include "RlhOsg/FlyManipulator.h"
#include "RlhOsg/OsgTexture.h"
#include "RlhUtil/formatstring.h"


#define ISLANDSIZE 20000


//
// Encapsulates Terrain/Heightmap/RenderBackend state into own OSG node
// Can be used to build new terrains
//
class TerrainScene : public osg::Geode {
	protected:
		
		struct GenerateChunk : public Terrain::GeometryChunkDB::Generator 
		{
			const NoiseIsland *island;
			GenerateChunk(const NoiseIsland *isl) : island(isl) {};
			
			virtual Terrain::GeometryChunk *create(const Terrain::ChunkKey &key) const
			{
				return new Terrain::GeometryChunk(island, key, 0, island->surfClass());
			}
		};
		
		NoiseIsland *heightMap;
		Terrain::GeometryChunkDB *chunkDB;
		osg::ref_ptr<HeightMapDrawable> drawable;
		
		bool _wireframe;
	
	public:
		TerrainScene(int size, int seed = SDL_GetTicks()) {
			heightMap = new NoiseIsland(size, seed/1000.0, 0.27*size, 0.1*size);
			chunkDB = new Terrain::GeometryChunkDB(new GenerateChunk(heightMap));
			drawable = new HeightMapDrawable(heightMap, chunkDB, true);
			
			// create biome maps
			std::vector<const Terrain::Biome*> biomes = heightMap->getBiomes();
			RlhUtil::Bitmap *biomeBitmap = heightMap->createBiomesIntensityBitmap(512);
			int biomeCount = biomes.size();
			Terrain::RenderBackend::TextureList biomeTextures;
			for (int i = 0; i < biomeCount; i += 4) {
				biomeTextures.push_back(RlhUtil::TextureManager::instance()->createTexture(
								biomeBitmap, 4*i, -1));
			}
			drawable->getRenderer()->addGlobalTextures("BiomeIntensities", biomeTextures);
			drawable->createUniformInt("BiomeCount");
			drawable->setUniform("BiomeCount", biomeCount);
			
			// create biome surface texture array
			Terrain::RenderBackend::TextureList surfaceTextures;
			for (int i = 0; i < biomeCount; i++)
				for (int j = 0; j < Terrain::SURFACE_COUNT; j++)
					surfaceTextures.push_back(biomes[i]->getSurfaceTexture(j));
			drawable->getRenderer()->addGlobalTextures("BiomeSurfaces", surfaceTextures);
			
			drawable->setShowWireframe(true);
			addDrawable(drawable);
		}
		
		~TerrainScene() {
			drawable = 0;
		};
		
		Terrain::HeightMapRenderer *renderer() const { return drawable->getRenderer(); }
		HeightMapDrawable *getDrawable() const { return drawable; }
		
		float height(float x, float y) {
			return heightMap->heightAt(x, y);
		}
};




class EventHandler : public osgGA::GUIEventHandler {
	protected:
		osg::ref_ptr<osg::Group> root;
		osg::ref_ptr<TerrainScene> currScene;
		int size;
		float lowestChunkSize;
		RlhOsg::FlyManipulator *fly;
		
		struct SpeedUpdater : public RlhOsg::FlyManipulator::SpeedUpdater {
			EventHandler *handler;
			
			virtual float updateSpeed(const osg::Vec3f &position, float currSpeed) {
				float h = handler->currScene->height(position.x(), position.y());
				float relH = position.z() - h;
				return 1.0 + relH * 0.5f;
			}
		};
		
		SpeedUpdater _updater;
		
	public:
		EventHandler(osg::Group *r, TerrainScene *s, RlhOsg::FlyManipulator *m)
			: root(r)
			, currScene(s)
			, size(ISLANDSIZE)
			, lowestChunkSize(16.)
			, fly(m)
		{
			_updater.handler = this;
			fly->setSpeedUpdater(&_updater);
		};
		
		virtual bool handle(const osgGA::GUIEventAdapter &ea, osgGA::GUIActionAdapter &aa) {
			if (ea.getEventType() != osgGA::GUIEventAdapter::KEYUP)
				return false;
			
			switch (ea.getKey()) {
				case 'x': currScene->getDrawable()->setShowWireframe(
							!currScene->getDrawable()->showWireframe()); break;
				case '+': currScene->renderer()->setDetailThreshold(
							currScene->renderer()->detailThreshold() * 2.0f);
							printf("detail = %g\n", currScene->renderer()->detailThreshold());
							break;
				case '-': currScene->renderer()->setDetailThreshold(
							currScene->renderer()->detailThreshold() / 2.0f);
							printf("detail = %g\n", currScene->renderer()->detailThreshold());
							break;
				case 'z': currScene->renderer()->setLowestChunkSize(lowestChunkSize /= 2); 
							printf("lcs = %g\n", lowestChunkSize); break;
				case 'h': currScene->renderer()->setLowestChunkSize(lowestChunkSize *= 2); 
							printf("lcs = %g\n", lowestChunkSize); break;
				case 'n': 
					{
						bool wframe = currScene->getDrawable()->showWireframe();
						root->removeChild(currScene.get());
						currScene = new TerrainScene(size, SDL_GetTicks());
						currScene->renderer()->setLowestChunkSize(lowestChunkSize);
						currScene->getDrawable()->setShowWireframe(wframe);
						root->addChild(currScene.get());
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
	RlhUtil::TextureManager::setTextureManager(new RlhOsg::OsgTextureManager());
    HeightMapDrawable::setShaderSource(
    	"data/NoiseIsland/terrain.frag", 
    	"data/NoiseIsland/terrain.vert", 
    	"data/NoiseIsland/noise.glsl");
	
	// create terrain scene
	TerrainScene *ts = new TerrainScene(ISLANDSIZE, 0);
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

	RlhOsg::FlyManipulator *fm = new RlhOsg::FlyManipulator(20, osg::Vec3f(ISLANDSIZE,ISLANDSIZE,ISLANDSIZE/2));
	frontView->setCameraManipulator(fm);
	
	// set terrain data
	frontView->addEventHandler(new EventHandler(root, ts, fm));
	frontView->setSceneData(root);

	while (!viewer.done()) {
		viewer.frame();
	}
	
    return 0;
}
