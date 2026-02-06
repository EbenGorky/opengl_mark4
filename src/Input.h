#pragma once

class Input
{
    GLFWwindow* window;
public:
    Input(GLFWwindow* window);
    ~Input();

    bool isKeyPressed(int key);

    short getRawX();
    short getRawY();
    short getRawZ();
    
    glm::vec2 getRawMouseXY();
};