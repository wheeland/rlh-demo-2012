#ifndef __TERRAIN_LIB_RENDERBACKEND_H__
#define __TERRAIN_LIB_RENDERBACKEND_H__


#include "RlhUtil/texture.h"
#include "TerrainLib/GeometryChunk.h"

#include <string>
#include <map>
#include <vector>
#include <list>


namespace Terrain {

// needs to be supplied to the TerrainRenderer
struct RenderInfo {
	int frame;
	float eye[3];
	float direction[3];
};

// abstracts from underlying rendering system (OpenGL, DirectX, OpenSceneGraph)
class RenderBackend {
	public:
		// texture management
		typedef std::vector<const RlhUtil::Texture*> TextureList;
		void bindTexture(const RlhUtil::Texture *tex, int unit);
		void unbindTexture(const RlhUtil::Texture *tex);
		void unbindTexture(int unit);
		void bindTextures(const TextureList &textures);
		
		// these should be called before any rendering is done
		virtual void createUniformFloat(std::string name, int size = 1) = 0;
		virtual void createUniformInt(std::string name, int size = 1) = 0;
		virtual void createUniformBool(std::string name, int size = 1) = 0;
		virtual void createUniformVec2(std::string name, int size = 1) = 0;
		virtual void createUniformVec3(std::string name, int size = 1) = 0;
		virtual void createUniformVec4(std::string name, int size = 1) = 0;
		virtual void createUniformTexture(std::string name, int size = 1) = 0;
		
		// scaler uniform setters (forward to array setters)
		void setUniform(std::string name, float value) { setUniformArrayF(name, &value, 1); };
		void setUniform(std::string name, const RlhUtil::Texture *sampler) { setUniformArrayTex(name, &sampler, 1); };
		void setUniform(std::string name, int value) { setUniformArrayI(name, &value, 1); };
		void setUniform(std::string name, bool value) { setUniform(name, (int)value); };
		void setUniform(std::string name, float x, float y);
		void setUniform(std::string name, float x, float y, float z);
		void setUniform(std::string name, float x, float y, float z, float w);
		
		// array uniform setters
		virtual void setUniformArrayI(std::string name, const int *values, int count) = 0;
		virtual void setUniformArrayF(std::string name, const float *values, int count) = 0;
		virtual void setUniformArray2F(std::string name, const float *values, int count) = 0;
		virtual void setUniformArray3F(std::string name, const float *values, int count) = 0;
		virtual void setUniformArray4F(std::string name, const float *values, int count) = 0;
		void setUniformArrayTex(std::string name, const RlhUtil::Texture *const *samplers, int count);
		void setUniformArrayTex(std::string name, const TextureList &textures);
		
		// geometry chunk data that is buffered and ready to be rendered.
		// should be done in buffer objects
		struct BufferedGeometry {
			GeometryChunk *geometryChunk;
			BufferedGeometry(GeometryChunk *g) : geometryChunk(g) {};
			virtual ~BufferedGeometry() {};
		};
		BufferedGeometry *createGeometryBuffer(GeometryChunk *geom);
		void deleteGeometryBuffer(BufferedGeometry *buffered);
		
		// wireframe turn on/off
		void setShowWireframe(bool sw) { _showWireframe = sw; };
		bool showWireframe() const { return _showWireframe; };
		
		// shader source, set once
		static void setShaderSource(const std::string &frag, const std::string &vert, const std::string &noise);
		
		// actual rendering
		virtual void startRendering() = 0;
		virtual void finishRendering() = 0;
		virtual void render(BufferedGeometry *buffer) = 0;
		virtual RenderInfo getRenderInfo() = 0;
		
	protected:
		RenderBackend();
		virtual ~RenderBackend();
		
		virtual void doBindTexture(const RlhUtil::Texture *tex, int unit) = 0;
		virtual void doUnbindTexture(int unit) = 0;
		virtual int maxTextureUnits() = 0;
		virtual int frame() = 0;
		
		virtual BufferedGeometry *doCreateGeometryBuffer(GeometryChunk *geom) = 0;
		
		int textureUnit(const RlhUtil::Texture *tex);
		static const std::string& fragShaderSource();
		static const std::string& vertShaderSource();
		static const std::string& noiseShaderSource();
		
		static void normalRender(RenderBackend *rb, BufferedGeometry *buff) {
			rb->render(buff);
		};
		
	private:
		bool _showWireframe;
		
		bool initializedTextureArrays;
		void assertTextureArrays();
		int getBindSpot();
		
		// which texture was bound at what time?
		struct TextureBinding {
			const RlhUtil::Texture *texture;
			int counter;
			TextureBinding() : texture(NULL), counter(0) {};
		};
		
		std::map<const RlhUtil::Texture*, int> textureToUnit;
		std::vector<TextureBinding> boundTextures;
		int textureBindCounter;
		
		ChunkMap<BufferedGeometry*> bufferedGeometry;
};

}


#endif /* __TERRAIN_LIB_RENDERBACKEND_H__ */

