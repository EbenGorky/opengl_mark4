#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Textures.h"
#include "FrameBuffer.h"

FrameBuffer::FrameBuffer() {
	glCreateFramebuffers(1, &handle);
}
FrameBuffer::~FrameBuffer() {
	glDeleteFramebuffers(1, &handle);
}

GLuint FrameBuffer::getHandle() {
	return handle;
}

void FrameBuffer::attachTexture(GLenum attachment, Texutres* texture, GLint level) {
	glNamedFramebufferTexture(handle, attachment, texture->getHandle(), level);
}