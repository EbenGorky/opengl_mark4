#include <iostream>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

#include "Input.h"
#include "fileReader.h"
#include "Shader.h"
#include "Program.h"
#include "Textures.h"
#include "FrameBuffer.h"

#include "VertuxArrayBuffer.h"
#include "VertuxBuffer.h"
#include "IndexBuffer.h"
#include "Camera.h"

#include "Mesh.h"
#include "Model.h"

GLFWwindow* window;
int width = 640, height = 480;

int main(int args, char* argv[])
{

    /*{std::vector<Vertex> vertices_vector = {
    // ---- Front face (0,0,1)
    {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f,  1.0f}, {0.0f, 0.0f}},
    {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f,  1.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f,  1.0f}, {1.0f, 1.0f}},
    {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f,  1.0f}, {0.0f, 1.0f}},

    // ---- Back face (0,0,-1)
    {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
    {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
    {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
    {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},

    // ---- Left face (-1,0,0)
    {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
    {{-0.5f, -0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
    {{-0.5f,  0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
    {{-0.5f,  0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

    // ---- Right face (1,0,0)
    {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
    {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
    {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

    // ---- Top face (0,1,0)
    {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
    {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},

    // ---- Bottom face (0,-1,0)
    {{-0.5f, -0.5f, -0.5f}, {0.0f,-1.0f, 0.0f}, {0.0f, 0.0f}},
    {{ 0.5f, -0.5f, -0.5f}, {0.0f,-1.0f, 0.0f}, {1.0f, 0.0f}},
    {{ 0.5f, -0.5f,  0.5f}, {0.0f,-1.0f, 0.0f}, {1.0f, 1.0f}},
    {{-0.5f, -0.5f,  0.5f}, {0.0f,-1.0f, 0.0f}, {0.0f, 1.0f}},
    };
    
    unsigned int indices[] = { // note that we start from 0!
        0,  1,  2,   2,  3,  0,  // Front
        4,  5,  6,   6,  7,  4,  // Back
        8,  9, 10,  10, 11,  8,  // Left
        12, 13, 14,  14, 15, 12,  // Right
        16, 17, 18,  18, 19, 16,  // Top
        20, 21, 22,  22, 23, 20   // Bottom
    };}*/
    
    /* Initialize the library */
    if (!glfwInit())
    return -1;
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(width, height, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    
    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    
    // gladLoadGL(glfwGetProcAddress);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    
    glfwSwapInterval(1);
    
    // Shader* vertuxshader = new Shader(GL_VERTEX_SHADER, "..\\src\\vertex.glsl");
    // Shader* fragmentshader = new Shader(GL_FRAGMENT_SHADER, "..\\src\\fragment.glsl");
    // Program* program = new Program(vertuxshader, fragmentshader, nullptr);
    Program* program = new Program("..\\src\\vertex.glsl", "..\\src\\fragment.glsl", "");
    
    // Mesh* meshtable = new Mesh(vertices, sizeof(vertices), indices, sizeof(indices));
    Model* tabelmodel = new Model("..\\src\\scene.gltf");
    const std::vector<Vertex>& vertices_vec = tabelmodel->GetVertices();
    const std::vector<unsigned int>& indices_vec = tabelmodel->GetIndices();
    Mesh* meshtable = new Mesh(vertices_vec, indices_vec);

    GLuint ModelLoc = glGetUniformLocation(program->getHandle(), "ModelMat");
    GLuint CamMatLoc = glGetUniformLocation(program->getHandle(), "CamMat");
    GLuint LightPosLoc = glGetUniformLocation(program->getHandle(), "lightpos");

	glm::mat4 model = glm::mat4(0.2f);
    // model = glm::rotate(model, 90.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 cammatrix;
    
    glm::vec3 lightpos = glm::vec3(0.0f, 0.0f, 0.0f);
    
    // glDepthFunc(GL_ALWAYS);
    
    Input* input = new Input(window);
    Camera* camera = new Camera(window,input);

    glm::vec2 mousepos;
    
    while (!glfwWindowShouldClose(window))
    {
        mousepos = input->getRawMouseXY();
        // std::cout<<"Mouse X: "<<mousepos.x<<" Mouse Y: "<<mousepos.y<<std::endl;
        // model = glm::rotate(model, 90.0f, glm::vec3(0.0f, 1.0f, 0.0f));
        // lightpos = glm::vec3(2.0f * sin((float)glfwGetTime()), -1.0f, 2.0f * cos((float)glfwGetTime())) * 500.0f;
		cammatrix = camera->get_cam_matrix(FREECAM);
        
        glEnable(GL_DEPTH);
        glEnable(GL_DEPTH_TEST);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        program->use();
		glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, &model[0][0]);
        glUniformMatrix4fv(CamMatLoc, 1, GL_FALSE, &cammatrix[0][0]);
        glUniform3f(LightPosLoc, lightpos.x, lightpos.y, lightpos.z);
        meshtable->draw();

        
        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}