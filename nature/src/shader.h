#ifndef __SHADER_H__
#define __SHADER_H__


#include <containers/list.h>

#include <GL/glew.h>
#include <GL/gl.h>


class Shader {
public:
	enum Type { VERTEX, FRAGMENT };
	
	Shader(Type t, const char *path);
	~Shader();
	GLuint get() const;

private:
	mutable bool created;
	mutable GLuint _shader;
	PtrList<char> lines;
	Type type;
};


class ShaderProgram {
private:
	PtrList<const Shader> _shaders;
	mutable GLuint _program;
	mutable bool created;

	void assertCreated() const;

public:
	ShaderProgram();
	~ShaderProgram();

	void use() const;
	GLuint uniform(const char *name) const;
	
	inline void addShader(const Shader *s) {
		_shaders.add(s);
	};

	inline static void unbind() {
		glUseProgram(0);
	};
};


#endif /* __SHADER_H__ */

