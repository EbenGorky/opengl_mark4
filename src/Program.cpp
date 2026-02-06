#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Shader.h"
#include "Program.h"

Program::Program(Shader* VertuxShader, Shader* FragmentShader, Shader* ComputeShader) {
    handle = glCreateProgram();
    if (VertuxShader) {
        glAttachShader(handle, VertuxShader->getHandle());
        std::cout << "sucessfully added Vertux Shader\n";
    }
    if (FragmentShader) {
        glAttachShader(handle, FragmentShader->getHandle());
        std::cout << "sucessfully added Fragment Shader\n";
    }
    if (ComputeShader) {
        glAttachShader(handle, ComputeShader->getHandle());
        std::cout << "sucessfully added Compute Shader\n";
    }
    glLinkProgram(handle);
    int sucesses;
    glGetProgramiv(handle, GL_LINK_STATUS, &sucesses);
    if (!sucesses) {
        //int maxlen = 512;
        //std::vector<GLchar> infologa;
        std::string infologa;
        glGetShaderInfoLog(handle, 1024, nullptr, &infologa[0]);

        //std::cout << "error in compiling (Shader Program) : " << infologa.data();
        std::cout << "error in compiling (Shader Program) : " << infologa;
        glDeleteShader(handle);
    }
    else std::cout << "Program created sucessfully\n";
}
Program::Program(std::string vertexpath, std::string fragmentpath, std::string computepath) {
    Shader* VertuxShader = (vertexpath.length() > 0) ? new Shader(GL_VERTEX_SHADER, vertexpath) : nullptr;
    Shader* FragmentShader = (fragmentpath.length() > 0) ? new Shader(GL_FRAGMENT_SHADER, fragmentpath) : nullptr;
    Shader* ComputeShader = (computepath.length() > 0) ? new Shader(GL_COMPUTE_SHADER, computepath) : nullptr;
    handle = glCreateProgram();
    if (VertuxShader) {
        glAttachShader(handle, VertuxShader->getHandle());
        std::cout << "sucessfully added Vertux Shader\n";
    }
    if (FragmentShader) {
        glAttachShader(handle, FragmentShader->getHandle());
        std::cout << "sucessfully added Fragment Shader\n";
    }
    if (ComputeShader) {
        glAttachShader(handle, ComputeShader->getHandle());
        std::cout << "sucessfully added Compute Shader\n";
    }
    glLinkProgram(handle);
    int sucesses;
    glGetProgramiv(handle, GL_LINK_STATUS, &sucesses);
    if (!sucesses) {
        //int maxlen = 512;
        //std::vector<GLchar> infologa;
        std::string infologa;
        glGetShaderInfoLog(handle, 1024, nullptr, &infologa[0]);

        //std::cout << "error in compiling (Shader Program) : " << infologa.data();
        std::cout << "error in compiling (Shader Program) : " << infologa;
        glDeleteShader(handle);
    }
    else std::cout << "Program created sucessfully\n";
}

Program::~Program() {
	std::cout << "Program destructed sucessfully";
}

void Program::use() {
    glUseProgram(handle);
}

GLuint Program::getHandle() {
    return handle;
}