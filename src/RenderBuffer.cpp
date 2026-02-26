#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "RenderBuffer.h"

RenderBuffer::RenderBuffer() {
    glGenRenderbuffers(1, &handle);
}
RenderBuffer::~RenderBuffer() {
    glDeleteRenderbuffers(1, &handle);
}

GLuint RenderBuffer::getHandle() {
    return handle;
}

void RenderBuffer::bind() {
    glBindRenderbuffer(GL_RENDERBUFFER, handle);
}

void RenderBuffer::SetStorage(GLenum internalFormat, GLsizei width, GLsizei height) {
    glRenderbufferStorage(GL_RENDERBUFFER, internalFormat, width, height);
}