#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
//#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "Textures.h"

extern GLFWwindow* window;

Texutres::Texutres() {
    int width, height; glfwGetWindowSize(window, &width, &height);
    glCreateTextures(GL_TEXTURE_2D, 1, &handle);
    glTextureStorage2D(handle, 1, GL_RGBA32F, width, height);
    glTextureParameteri(handle, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(handle, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(handle, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(handle, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindImageTexture(0, handle, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
}

Texutres::Texutres(std::string img_path) {
    int width, height, num;
	//std::cout << img_path.c_str() << std::endl;
    unsigned char* data;
	stbi_set_flip_vertically_on_load(true);
    {
		char* path = (char*)img_path.c_str();
        data = stbi_load(path, &width, &height, &num, 4);
	    if (!data) std::cout << "Failed to load texture" << std::endl;
    }
    glCreateTextures(GL_TEXTURE_2D, 1, &handle);
    glTextureStorage2D(handle, 1, GL_RGBA16F, width, height);
    glTextureParameteri(handle, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(handle, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(handle, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(handle, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindImageTexture(0, handle, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
    
	add_data(data, width, height);
	glGenerateMipmap(handle);
	stbi_image_free(data);
}

Texutres::~Texutres() {
    glDeleteTextures(1, &handle);
}

void Texutres::bind() {
    //glBindImageTexture(0, handle, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
    glBindTextureUnit(0, handle);
}

void Texutres::unbind() {
    //glBindImageTexture(0, 0, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
    glBindTextureUnit(0, 0);
}

void Texutres::add_data(unsigned char* data, int width, int height) {
    glTextureSubImage2D(handle, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, data);
    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    //glGenerateMipmap(GL_TEXTURE_2D);
}

GLuint Texutres::getHandle() {
    return handle;
}