#ifndef __RENDERBACKEND_H__
#define __RENDERBACKEND_H__


#include "texture.h"
#include "geometrychunk.h"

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
		virtual void startRendering() = 0;
		virtual void finishRendering() = 0;
		
		virtual RenderInfo getRenderInfo() = 0;
		
		virtual void createUniformArrayTextures(std::string name, int size) = 0;
		virtual void createUniformArrayFloats(std::string name, int size) = 0;
		
		virtual void setUniform(std::string name, float value, int elem = -1) = 0;
		virtual void setUniform(std::string name, int value, int elem = -1) = 0;
		virtual void setUniform(std::string name, bool value, int elem = -1) = 0;
		virtual void setUniform(std::string name, float x, float y, int elem = -1) = 0;
		virtual void setUniform(std::string name, float x, float y, float z, int elem = -1) = 0;
		virtual void setUniform(std::string name, float x, float y, float z, float w, int elem = -1) = 0;
		virtual void setUniform(std::string name, Texture *sampler, int elem = -1) = 0;
		
		typedef std::vector<Texture*> TextureList;
		void bindTexture(Texture *tex, int unit);
		void unbindTexture(Texture *tex);
		void unbindTexture(int unit);
		void bindTextures(const TextureList &textures);
		
		// geometry chunk data that is buffered and ready to be rendered.
		// should be done in buffer objects
		struct BufferedGeometry {
			GeometryChunk *geometryChunk;
			BufferedGeometry(GeometryChunk *g) : geometryChunk(g) {};
			virtual ~BufferedGeometry() {};
		};
		BufferedGeometry *createGeometryBuffer(GeometryChunk *geom);
		void deleteGeometryBuffer(BufferedGeometry *buffered);
		
		virtual void render(BufferedGeometry *buffer) = 0;
		
		void setShaderSource(const std::string &frag, const std::string &vert);
		
		void setShowWireframe(bool sw) { _showWireframe = sw; };
		bool showWireframe() const { return _showWireframe; };
		
	protected:
		RenderBackend();
		
		virtual void doBindTexture(Texture *tex, int unit) = 0;
		virtual void doUnbindTexture(int unit) = 0;
		virtual int maxTextureUnits() = 0;
		virtual int frame() = 0;
		
		virtual BufferedGeometry *doCreateGeometryBuffer(GeometryChunk *geom) = 0;
		virtual void doDeleteGeometryBuffer(BufferedGeometry *buffered) = 0;
		
		int textureUnit(Texture *tex);
		const std::string& fragShaderSource() const { return _fragShaderSource; };
		const std::string& vertShaderSource() const { return _vertShaderSource; };
		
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
			Texture *texture;
			int counter;
			TextureBinding() : texture(NULL), counter(0) {};
		};
		
		std::map<Texture*, int> textureToUnit;
		std::vector<TextureBinding> boundTextures;
		int textureBindCounter;
		
		ChunkMap<BufferedGeometry*> bufferedGeometry;
		
		std::string _fragShaderSource;
		std::string _vertShaderSource;
};

}


#endif /* __RENDERBACKEND_H__ */

