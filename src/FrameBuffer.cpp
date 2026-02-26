#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Textures.h"
#include "RenderBuffer.h"
#include "FrameBuffer.h"

FrameBuffer::FrameBuffer() {
	glGenFramebuffers(1, &handle);
	bind();
}
FrameBuffer::~FrameBuffer() {
	glDeleteFramebuffers(1, &handle);
}

GLuint FrameBuffer::getHandle() {
	return handle;
}

void FrameBuffer::bind() {
	glBindFramebuffer(GL_FRAMEBUFFER, handle);
}

void FrameBuffer::attachTexture(GLenum attachment, Textures* texture, GLint level) {
	glFramebufferTexture2D(GL_FRAMEBUFFER, attachment, GL_TEXTURE_2D, texture->getHandle(), level);
}

void FrameBuffer::attachRenderBuffer(GLenum attachment, RenderBuffer* renderBuffer) {
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachment, GL_RENDERBUFFER, renderBuffer->getHandle());
}