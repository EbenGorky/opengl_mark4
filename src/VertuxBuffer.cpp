#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "VertuxBuffer.h"

VertuxBuffer::VertuxBuffer() {
	glGenBuffers(1, &handle);
}
VertuxBuffer::~VertuxBuffer() {
	glDeleteBuffers(1, &handle);
}

void VertuxBuffer::bind() {
	glBindBuffer(GL_ARRAY_BUFFER, handle);
}

void VertuxBuffer::bufferdata(GLsizeiptr size, const void* data, GLenum usage) {
	glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

GLuint VertuxBuffer::getHandle() {
	return handle;
}