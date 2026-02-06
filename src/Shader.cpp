#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Shader.h"
#include "fileReader.h"

Shader::Shader(GLenum shadertype,std::string dir) {
    this->shadertype = shadertype;
    shadercode = fileReader::readfile(dir);
    std::string version;
    switch (shadertype) {
    case GL_COMPUTE_SHADER: version = "Compute"; break;
    case GL_VERTEX_SHADER: version = "Vertux"; break;
    case GL_FRAGMENT_SHADER: version = "Fragment"; break;
    }

    handle = glCreateShader(shadertype);
    {
        const char* c = shadercode.c_str();
        glShaderSource(handle, 1, &c, 0);
    }
    glCompileShader(handle);
    int sucesses;
    glGetShaderiv(handle, shadertype, &sucesses);
    if (!sucesses) {
        GLint maxlen = 1024*4;
        //glGetShaderiv(handle, GL_INFO_LOG_LENGTH, &maxlen);
        //std::vector<GLchar> infologa;
        char* infologa = nullptr;
        //glGetShaderInfoLog(handle, maxlen, &maxlen, &infologa[0]);
        glGetShaderInfoLog(handle, maxlen, nullptr, infologa);
        
        //std::cout << "error in compiling (" << version << " Shader) : \n" << infologa.data();
        std::cout << "error in compiling (" << version << " Shader) : \n" << infologa;
        glDeleteShader(handle);
    }
    else {
        std::cout << "sucessfully created " << version << " Shader \n";
    }
}

Shader::~Shader() {
    glDeleteShader(handle);
}

GLuint Shader::getHandle() {
    return handle;
}