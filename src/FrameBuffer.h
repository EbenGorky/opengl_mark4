#pragma once

class FrameBuffer {
	GLuint handle;
public:

	FrameBuffer();
	~FrameBuffer();

	void attachTexture(GLenum attachment, Texutres* texture, GLint level);
	GLuint getHandle();
};