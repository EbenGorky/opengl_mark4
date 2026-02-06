#include <iostream>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "VertuxArrayBuffer.h"

VertuxArrayBuffer::VertuxArrayBuffer() {
	glGenVertexArrays(1, &handle);
}
VertuxArrayBuffer::~VertuxArrayBuffer() {
	glDeleteVertexArrays(1, &handle);
}

void VertuxArrayBuffer::bind() {
	glBindVertexArray(handle);
}

void VertuxArrayBuffer::float_VertexAttributePointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid* pointer) {
	glVertexAttribPointer(index, size, type, normalized, stride , pointer);
	glEnableVertexAttribArray(index);
}

GLuint VertuxArrayBuffer::getHandle() {
	return handle;
}