#pragma once

struct Vertex {
    glm::vec3 pos;      // 3 floats
    glm::vec3 normal;   // 3 floats
    glm::vec2 texCoord; // 2 floats
};

struct aiNode;
struct aiScene;
struct aiMesh;

class Mesh {
private:
    unsigned int vertSize, indexSize;
    VertuxBuffer* vbo;
    IndexBuffer* ibo;
public:
    VertuxArrayBuffer* vao;
    Mesh(float* vertices, unsigned int vertSize, unsigned int* indices, unsigned int indexSize);
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    void draw();
};