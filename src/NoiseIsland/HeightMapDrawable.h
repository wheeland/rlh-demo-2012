#ifndef __TERRAIN_OSG_DRAWABLE_H__
#define __TERRAIN_OSG_DRAWABLE_H__


#include "TerrainLib/RenderBackend.h"
#include "TerrainLib/HeightMapRenderer.h"

#include <osg/Drawable>
#include <osg/Texture2D>


class HeightMapDrawable : public osg::Drawable, public Terrain::RenderBackend {
	public:
		HeightMapDrawable(Terrain::HeightMap *t, Terrain::GeometryChunkDB *chunkDB, bool ownObjects = false);
		HeightMapDrawable(const HeightMapDrawable &other, const osg::CopyOp &copyop);
		virtual ~HeightMapDrawable();

		Terrain::HeightMapRenderer *getRenderer() { return renderer; };
		
		/**
		 * Implementations of RenderBackend virtual functions
		 */
		virtual void startRendering();
		virtual void finishRendering();
		
		virtual Terrain::RenderInfo getRenderInfo();
		
		// these should be called before any rendering is done
		virtual void createUniformFloat(std::string name, int size = 1);
		virtual void createUniformInt(std::string name, int size = 1);
		virtual void createUniformBool(std::string name, int size = 1);
		virtual void createUniformVec2(std::string name, int size = 1);
		virtual void createUniformVec3(std::string name, int size = 1);
		virtual void createUniformVec4(std::string name, int size = 1);
		virtual void createUniformTexture(std::string name, int size = 1);
		
		virtual void setUniformArrayI(std::string name, const int *values, int count);
		virtual void setUniformArrayF(std::string name, const float *values, int count);
		virtual void setUniformArray2F(std::string name, const float *values, int count);
		virtual void setUniformArray3F(std::string name, const float *values, int count);
		virtual void setUniformArray4F(std::string name, const float *values, int count);
		
		virtual void render(BufferedGeometry *geom);
		
		/**
		 * Implementations of osg::Drawable virtual functions
		 */
		virtual void drawImplementation(osg::RenderInfo &renderInfo) const;
		virtual osg::BoundingBox computeBound() const;
		
		virtual osg::Object *cloneType() const { return NULL; };
		virtual osg::Object *clone(const osg::CopyOp& copyop) const { return new HeightMapDrawable(*this, copyop); };
		virtual bool isSameKindAs(const osg::Object* obj) const { return dynamic_cast<const HeightMapDrawable*>(obj) != NULL; };
		virtual const char* className() const { return "HeightMapDrawable"; };
		
		/**
		 * For statistics gathering
		 */
		virtual bool supports(const osg::PrimitiveFunctor&) const { return true; }
		virtual void accept(osg::PrimitiveFunctor&) const;
		
	protected:
		virtual void doBindTexture(const RlhUtil::Texture *tex, int unit);
		virtual void doUnbindTexture(int unit);
		virtual int maxTextureUnits();

		virtual BufferedGeometry *doCreateGeometryBuffer(Terrain::GeometryChunk *geom);
		
		virtual int frame() { return currFrame; };
		
		struct OsgBuffer : public BufferedGeometry {
			osg::ref_ptr<osg::Vec3Array> vertexArray;
#ifdef TERRAIN_LIB_STORE_NORMALS_AS_BYTES
			osg::ref_ptr<osg::Vec3bArray> normalArray;
#else
			osg::ref_ptr<osg::Vec3Array> normalArray;
#endif
			osg::ref_ptr<osg::Vec4ubArray> surfaceArray;
			osg::ref_ptr<osg::DrawElementsUShort> indexArray;
			
			unsigned int normalOffset;
			unsigned int terrainIndicesCount;
			unsigned int ribbonIndicesCount;
			unsigned int wireframeIndicesCount;
			
			OsgBuffer(Terrain::GeometryChunk *geom);
		};
		
	private:
		Terrain::HeightMap *_heightMap;
		Terrain::GeometryChunkDB *_chunkDB;
		Terrain::HeightMapRenderer *renderer;
		
		bool _ownObjects;	// height map and chunk DB
		
		mutable int currFrame;
		mutable osg::RenderInfo *currRenderInfo;
		mutable osg::State *currState;
		mutable osg::ref_ptr<osg::GL2Extensions> _extensions;
		
		// for statistics gathering
		int lastChunksDrawn;
		int chunksDrawn;
		
		osg::ref_ptr<osg::Program> terrainProgram;
};


#endif /* __TERRAIN_OSG_DRAWABLE_H__ */
