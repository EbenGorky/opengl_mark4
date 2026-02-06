#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Input.h"

Input::Input(GLFWwindow* window) : window(window) {

}

Input::~Input() {

}

bool Input::isKeyPressed(int key)
{
    return glfwGetKey(window, key) == GLFW_PRESS;
}

short Input::getRawX()
{
    return (glfwGetKey(window, GLFW_KEY_A)+glfwGetKey(window, GLFW_KEY_LEFT)) - (glfwGetKey(window, GLFW_KEY_D)+glfwGetKey(window, GLFW_KEY_RIGHT));
}

short Input::getRawY()
{
    return (glfwGetKey(window, GLFW_KEY_W)+glfwGetKey(window, GLFW_KEY_UP)) - (glfwGetKey(window, GLFW_KEY_S)+glfwGetKey(window, GLFW_KEY_DOWN));
}

short Input::getRawZ()
{
    return (glfwGetKey(window, GLFW_KEY_Q)) - (glfwGetKey(window, GLFW_KEY_E));
}

glm::vec2 Input::getRawMouseXY()
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    return {xpos, ypos};
}