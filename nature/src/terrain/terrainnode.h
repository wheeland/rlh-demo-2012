#ifndef __TERRAINNODE_H__
#define __TERRAINNODE_H__


class TerrainNode;


#include <vec3.h>

#include <containers/list.h>
#include <terrain/terrain.h>
#include <terrain/chunkdata.h>
#include <terrain/surfacechunk.h>

#ifdef WIN32
#include <windows.h>
#endif

#include <GL/glew.h>
#include <GL/gl.h>

#include <cstdio>
#include <cstring>
#include <cstdlib>


class Shader {
public:
	enum Type { VERTEX, FRAGMENT };

private:
	mutable bool created;
	mutable GLuint _shader;
	PtrList<char> lines;
	Type type;

public:
	Shader(Type t, const char *path)
		: created(false), _shader(0), type(t)
	{
		FILE *f = fopen(path, "r");
		char buffer[1024];

		while (fgets(buffer, 1024, f)) {
			lines.add(strdup(buffer));
		}

		fclose(f);
	};

	~Shader() {
		for (int i = 0; i < lines.size(); i++)
			free(lines[i]);
		if (created)
			glDeleteShader(_shader);
	};

	GLuint get() const {
		if (!created) {
			created = true;
			_shader = glCreateShader((type == FRAGMENT) ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER);
			glShaderSource(_shader, lines.size(), lines.data(), 0);
			glCompileShader(_shader);

			// get info log
			char buffer[4096];
			int len;
			glGetShaderInfoLog(_shader, 4096, &len, buffer);
			printf("%s\n", buffer);
		}
		return _shader;
	};
};


class ShaderProgram {
private:
	PtrList<const Shader> _shaders;
	mutable GLuint _program;
	mutable bool created;

	void assertCreated() const {
		if (!created) {
			created = true;
			_program = glCreateProgram();
			for (int i = 0; i < _shaders.size(); i++)
				glAttachShader(_program, _shaders[i]->get());
			glLinkProgram(_program);
		}
	};

public:
	ShaderProgram() : _program(0), created(false) {};
	~ShaderProgram() {
		if (created)
			glDeleteProgram(_program);
	};

	inline void addShader(const Shader *s) {
		_shaders.add(s);
	};

	void use() const {
		assertCreated();
		glUseProgram(_program);
	};

	inline static void unbind() {
		glUseProgram(0);
	};

	GLuint uniform(const char *name) const {
		assertCreated();
		return glGetUniformLocation(_program, name);
	}
};


class TerrainNode {
public:
	TerrainNode(Terrain *t, const ChunkKey &chunkKey = ChunkKey(0,0,0));
	~TerrainNode();
	int render(TerrainRenderOptions *options);
	
private:
	bool chunkDataAvailable(bool force = false);
	void releaseChunkData();
	void releaseChildrenChunkData();

#ifdef USE_SHADERS
	static ShaderProgram *program();
#endif
	
	void renderChunkData(TerrainRenderOptions *options);
	
	Terrain *terrain;
	ChunkKey key;
	
	// extents of this node
	int xStart;
	int yStart;
	int totalSize;
	
	// either one of those two must be non-null
	ChunkData *chunkData;
	SurfaceChunk *surfaceChunk;
	
	TerrainNode **children;
	
	// does this node or any of its descendants still have ChunkData?
	bool hasChunkData;
};


#endif /* __TERRAINNODE_H__ */

