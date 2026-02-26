#pragma once

class RenderBuffer {
    GLuint handle;
public:
    RenderBuffer();
    ~RenderBuffer();
    void bind();
    void SetStorage(GLenum internalFormat, GLsizei width, GLsizei height);
    GLuint getHandle();
};