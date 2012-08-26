#include <shader.h>

#include <cstdio>
#include <cstring>
#include <cstdlib>



Shader::Shader(Type t, const char *path)
	: created(false), _shader(0), type(t)
{
	FILE *f = fopen(path, "r");
	char buffer[1024];

	while (fgets(buffer, 1024, f)) {
		lines.add(strdup(buffer));
	}

	fclose(f);
}


Shader::~Shader() {
	for (int i = 0; i < lines.size(); i++)
		free(lines[i]);
	if (created)
		glDeleteShader(_shader);
}


GLuint Shader::get() const {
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
}


void ShaderProgram::assertCreated() const {
	if (!created) {
		created = true;
		_program = glCreateProgram();
		for (int i = 0; i < _shaders.size(); i++)
			glAttachShader(_program, _shaders[i]->get());
		glLinkProgram(_program);
	}
}


ShaderProgram::ShaderProgram() : _program(0), created(false) {
}


ShaderProgram::~ShaderProgram() {
	if (created)
		glDeleteProgram(_program);
}


void ShaderProgram::use() const {
	assertCreated();
	glUseProgram(_program);
}


GLuint ShaderProgram::uniform(const char *name) const {
	assertCreated();
	return glGetUniformLocation(_program, name);
}

