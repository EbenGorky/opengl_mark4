#pragma once

class IndexBuffer {
	GLuint handle;
public:


	IndexBuffer();
	~IndexBuffer();

	void bind();
	void bufferdata(GLsizeiptr size, const void* data, GLenum usage);
};