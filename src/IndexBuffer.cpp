#include <iostream>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "IndexBuffer.h"

IndexBuffer::IndexBuffer() {
	glGenBuffers(1, &handle);
}
IndexBuffer::~IndexBuffer() {
	glDeleteBuffers(1, &handle);
}

void IndexBuffer::bind() {
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
}

void IndexBuffer::bufferdata(GLsizeiptr size, const void* data, GLenum usage) {
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, usage);
}