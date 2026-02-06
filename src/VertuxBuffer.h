#pragma once

class VertuxBuffer {
	GLuint handle;
public:
	

	VertuxBuffer();
	~VertuxBuffer();

	void bind();
	void bufferdata(GLsizeiptr size, const void* data, GLenum usage);

	GLuint getHandle();
};