#pragma once

class FrameBuffer {
	GLuint handle;
public:

	FrameBuffer();
	~FrameBuffer();

	void bind();
	void attachTexture(GLenum attachment, Textures* texture, GLint level);
	void attachRenderBuffer(GLenum attachment, RenderBuffer* renderBuffer);
	GLuint getHandle();
};