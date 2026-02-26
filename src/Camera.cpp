#include <iostream>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/constants.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

#include "Input.h"
#include "Camera.h"

Camera::Camera(GLFWwindow* window,Input* input) {
    this->window = window;
    this->input = (input != nullptr) ? input : new Input(window);
    glfwGetWindowSize(window, &width,&height);
    proj = glm::perspective(glm::radians(45.0f), width / (float)height, 0.1f, 1000.0f);
    unit = 2.0f;
    pos = glm::vec3(150.0f,70.0f,0.0f);
    // pos = glm::vec3(0.0f,0.0f,0.0f);
    orientation = glm::vec3(0.0f,0.0f,1.0f);
    std::cout<<"Camera class is created sucessfully!";
}
Camera::~Camera() {

}

void Camera::FreeCam() {

    glm::vec2 mousepos = input->getRawMouseXY();
    glm::mat4 rotmat = glm::yawPitchRoll(glm::radians(mousepos.x * 0.1f), glm::radians(-mousepos.y * 0.1f), 0.0f);
    orientation = glm::vec3(rotmat * glm::vec4(0.0f,0.0f,1.0f,0.0f));
    
    pos += glm::vec3(rotmat * glm::vec4(input->getRawX()*unit,0.0f*unit,input->getRawY()*unit,0.0f));
    pos.y += input->getRawZ() * unit;
}

glm::mat4 Camera::get_cam_matrix(CameraType type) {
    switch(type) {
        case FREECAM:
            FreeCam();
            break;
        default:
            break;
    }
    glm::mat4 view = glm::lookAt(pos, pos + orientation, glm::vec3(0, 1, 0));
    return proj * view;
}