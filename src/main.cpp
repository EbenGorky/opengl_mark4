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
#include "RenderBuffer.h"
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

    /*
    std::vector<Vertex> vertices_vector = {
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
    
    std::vector<unsigned int> indices = { // note that we start from 0!
        0,  1,  2,   2,  3,  0,  // Front
        4,  5,  6,   6,  7,  4,  // Back
        8,  9, 10,  10, 11,  8,  // Left
        12, 13, 14,  14, 15, 12,  // Right
        16, 17, 18,  18, 19, 16,  // Top
        20, 21, 22,  22, 23, 20   // Bottom
    };
    */
    
    float quadVertices[] = {
        // positions   // texCoords
        -1.0f,  1.0f,   0.0f, 1.0f,  // 0 top-left
        -1.0f, -1.0f,   0.0f, 0.0f,  // 1 bottom-left
         1.0f, -1.0f,   1.0f, 0.0f,  // 2 bottom-right
         1.0f,  1.0f,   1.0f, 1.0f   // 3 top-right
    };
    unsigned int quadIndices[] = {
        0, 1, 2,
        0, 2, 3
    };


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
    
    Program* program = new Program("..\\src\\vertex.glsl", "..\\src\\fragment.glsl", "");
    Program* quad_program = new Program("..\\src\\screen_quad_vert.glsl", "..\\src\\screen_quad_frag.glsl", "");
    
    // Mesh* meshtable = new Mesh(vertices, sizeof(vertices), indices, sizeof(indices));
    Model* tabelmodel = new Model(window, program, "..\\src\\scene.gltf");

    GLuint ModelLoc = glGetUniformLocation(program->getHandle(), "ModelMat");
    GLuint CamMatLoc = glGetUniformLocation(program->getHandle(), "CamMat");
    GLuint LightPosLoc = glGetUniformLocation(program->getHandle(), "lightpos");
    // GLuint texloc = glGetUniformLocation(program->getHandle(), "diffuseMap");

	glm::mat4 model = glm::mat4(0.2f);
	// glm::mat4 model = glm::mat4(1.0f);
    // model = glm::rotate(model, 90.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 cammatrix;
    
    glm::vec3 lightpos = glm::vec3(0.0f, 200.0f, 0.0f);
    
    // glDepthFunc(GL_ALWAYS);
    
    Input* input = new Input(window);
    Camera* camera = new Camera(window,input);

    glm::vec2 mousepos;

    FrameBuffer* framebuffer = new FrameBuffer();
    Textures* ColorTexture = new Textures(width, height, GL_RGB, GL_RGB, GL_UNSIGNED_BYTE);
    framebuffer->attachTexture(GL_COLOR_ATTACHMENT0, ColorTexture, 0);
    
    RenderBuffer* rbo = new RenderBuffer();
    rbo->bind();
    rbo->SetStorage(GL_DEPTH24_STENCIL8, width, height);
    framebuffer->attachRenderBuffer(GL_DEPTH_STENCIL_ATTACHMENT, rbo);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    std::cout << "Framebuffer error!" << std::endl;
    else
    std::cout << "Framebuffer complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);


    VertuxArrayBuffer* quadVBO = new VertuxArrayBuffer();
    VertuxBuffer* quadVBOData = new VertuxBuffer();
    IndexBuffer* quadIBO = new IndexBuffer();
    quadVBO->bind();
    quadVBOData->bind();
    quadIBO->bind();
    quadVBOData->bufferdata(sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    quadIBO->bufferdata(sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);
    quadVBO->float_VertexAttributePointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    quadVBO->float_VertexAttributePointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));


    
    while (!glfwWindowShouldClose(window))
    {
        mousepos = input->getRawMouseXY();
        // std::cout<<"Mouse X: "<<mousepos.x<<" Mouse Y: "<<mousepos.y<<std::endl;
        // model = glm::rotate(model, 90.0f, glm::vec3(0.0f, 1.0f, 0.0f));
        // lightpos = glm::vec3(2.0f * sin((float)glfwGetTime()), -1.0f, 2.0f * cos((float)glfwGetTime())) * 500.0f;
		cammatrix = camera->get_cam_matrix(FREECAM);
        
        // render to framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer->getHandle());
        // glViewport(0, 0, width, height);  // VERY IMPORTANT
        // glEnable(GL_DEPTH);
        glEnable(GL_DEPTH_TEST);
        
        //glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        program->use();
        // glUniform1i(texloc,0);
		glUniformMatrix4fv(ModelLoc, 1, GL_FALSE, &model[0][0]);
        glUniformMatrix4fv(CamMatLoc, 1, GL_FALSE, &cammatrix[0][0]);
        glUniform3f(LightPosLoc, lightpos.x, lightpos.y, lightpos.z);
        tabelmodel->draw();
        
        
        // render to default framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        // glViewport(0, 0, width, height);  // VERY IMPORTANT
        glDisable(GL_DEPTH_TEST);
        //glDisable(GL_CULL_FACE);
        // glClear(GL_COLOR_BUFFER_BIT);
        quad_program->use();
        quadVBO->bind();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, ColorTexture->getHandle());
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        
        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}