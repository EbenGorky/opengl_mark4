#pragma once

struct Vertex {
    glm::vec3 pos;      // 3 floats
    glm::vec3 normal;   // 3 floats
    glm::vec2 texCoord; // 2 floats
};

struct aiNode;
struct aiScene;
struct aiMesh;
struct Program;
struct Textures;

class Mesh {
private:
    Program* program;
    GLuint base_color_tex_loc;
    GLuint metalic_color_tex_loc;
    GLuint normal_color_tex_loc;
    unsigned int vertSize, indexSize;
    VertuxBuffer* vbo;
    IndexBuffer* ibo;
    std::vector<Textures*> textures;
public:
    VertuxArrayBuffer* vao;
    Mesh(float* vertices, unsigned int vertSize, unsigned int* indices, unsigned int indexSize);
    Mesh(Program* program, std::vector<Vertex>& vertices, std::vector<unsigned int>& indices, std::vector<Textures*> textures);
    ~Mesh();

    void draw();
};