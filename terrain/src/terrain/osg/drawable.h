#ifndef __TERRAIN_OSG_DRAWABLE_H__
#define __TERRAIN_OSG_DRAWABLE_H__


#include "terrain/renderbackend.h"
#include "terrain/terrainrenderer.h"
#include <osg/Drawable>
#include <osg/Texture2D>


namespace Terrain {

class TerrainDrawable : public osg::Drawable, public RenderBackend {
	public:
		TerrainDrawable(Terrain *t);
		TerrainDrawable(const TerrainDrawable &other, const osg::CopyOp &copyop = osg::CopyOp::SHALLOW_COPY);
		~TerrainDrawable();

		TerrainRenderer *getRenderer() { return renderer; };
		
		/**
		 * Implementations of RenderBackend virtual functions
		 */
		virtual void startRendering();
		virtual void finishRendering();
		
		virtual RenderInfo getRenderInfo();
		
		virtual Texture *loadTexture(const std::string &path);
		virtual Texture *createTexture(const Bitmap *bitmap);
		
		virtual void setUniform(std::string name, int value);
		virtual void setUniform(std::string name, bool value);
		virtual void setUniform(std::string name, float value);
		virtual void setUniform(std::string name, float x, float y);
		virtual void setUniform(std::string name, float x, float y, float z);
		virtual void setUniform(std::string name, float x, float y, float z, float w);
		virtual void setUniform(std::string name, Texture *sampler);
		
		virtual void render(BufferedGeometry *geom);
		
		/**
		 * Implementations of osg::Drawable virtual functions
		 */
		virtual void drawImplementation(osg::RenderInfo &renderInfo) const;
		virtual osg::BoundingBox computeBound() const;
		
		virtual osg::Object *cloneType() const {
			return new TerrainDrawable(NULL);
		};
		virtual osg::Object *clone(const osg::CopyOp& copyop) const {
			return new TerrainDrawable(*this, copyop);
		};
		virtual bool isSameKindAs(const osg::Object* obj) const {
			return dynamic_cast<const TerrainDrawable*>(obj) != NULL;
		};
		virtual const char* className() const {
			return "TerrainDrawable";
		};
		
		/**
		 * For statistics gathering
		 */
		virtual bool supports(const osg::PrimitiveFunctor&) const { return true; }
		virtual void accept(osg::PrimitiveFunctor&) const;
		
	protected:
		virtual void doBindTexture(Texture *tex, int unit);
		virtual void doUnbindTexture(int unit);
		virtual int maxTextureUnits();

		virtual BufferedGeometry *doCreateGeometryBuffer(GeometryChunk *geom);
		virtual void doDeleteGeometryBuffer(BufferedGeometry *buffered);
		
		virtual int frame() { return currFrame; };
		
		struct OsgTexture : public Texture {
			osg::ref_ptr<osg::Texture2D> texture;
		};
		
		struct OsgBuffer : public BufferedGeometry {
			osg::ref_ptr<osg::Vec3Array> vertexArray;
			osg::ref_ptr<osg::Vec3Array> normalArray;
			osg::ref_ptr<osg::DrawElementsUShort> indexArray;
			
			int normalOffset;
			int terrainIndicesCount;
			int ribbonIndicesCount;
			int wireframeIndicesCount;
			
			OsgBuffer(GeometryChunk *geom);
		};
		
	private:
		Terrain *terrain;
		TerrainRenderer *renderer;
		
		mutable int currFrame;
		mutable osg::RenderInfo *currRenderInfo;
		mutable osg::State *currState;
		
		// for statistics gathering
		int lastChunksDrawn;
		int chunksDrawn;
		
		osg::ref_ptr<osg::Program> terrainProgram;
		
		static Texture *createTexture(osg::Image *image);
};

}

#endif /* __TERRAIN_OSG_DRAWABLE_H__ */
