#pragma once

class Textures {
	GLFWwindow* window;
	GLuint handle;
public:
	GLenum internalFormat;
	int width, height, format;
	
	Textures(GLFWwindow* window, std::string img_path);
	Textures(int w, int h, GLenum internalFmt, GLenum fmt, GLenum type);
	~Textures();

	void bind(GLenum textureUnit);
	void unbind();

	GLuint getHandle();
};