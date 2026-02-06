#pragma once

class Program {
	GLuint handle;
public:

	Program(Shader*, Shader*, Shader*);
	Program(std::string vertexpath, std::string fragmentpath, std::string computepath);
	~Program();

	void use();

	GLuint getHandle();

};