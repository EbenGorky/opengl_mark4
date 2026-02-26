#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
//#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "Textures.h"

Textures::Textures(GLFWwindow* window,std::string img_path) {
    this->window = window;
    glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int channels;
    // std::cout<<img_path<<std::endl;
    unsigned char* data = stbi_load(img_path.c_str(), &width, &height, &channels, 0);

    if (data)
    {
        format = (channels == 4) ? GL_RGBA : GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture\n";
    }

    stbi_image_free(data);
}
Textures::Textures(int w, int h, GLenum internalFmt, GLenum fmt, GLenum type)
{
    width = w;
    height = h;
    internalFormat = internalFmt;
    format = fmt;

    glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, type, nullptr); // ✅ NO IMAGE DATA

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}


Textures::~Textures() {
    glDeleteTextures(1, &handle);
}

void Textures::bind(GLenum textureUnit) {
    //glBindImageTexture(0, handle, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
    // glBindTextureUnit(0, handle);
    glActiveTexture(textureUnit);
    glBindTexture(GL_TEXTURE_2D, handle);
}

void Textures::unbind() {
    //glBindImageTexture(0, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
    // glBindTextureUnit(0, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

GLuint Textures::getHandle() {
    return handle;
}