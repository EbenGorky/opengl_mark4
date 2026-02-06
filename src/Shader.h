#pragma once

class Shader {
	GLuint handle;
public:

	std::string shadercode;
	GLenum shadertype;

	Shader(GLenum,std::string);
	~Shader();

	GLuint getHandle();
};