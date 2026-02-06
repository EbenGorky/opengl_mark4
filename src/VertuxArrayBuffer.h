#pragma once

class VertuxArrayBuffer {
	GLuint handle;
public:


	VertuxArrayBuffer();
	~VertuxArrayBuffer();

	void bind();
	void float_VertexAttributePointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid* pointer);

	GLuint getHandle();
};