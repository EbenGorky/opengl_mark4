#pragma once

// struct MeshData
// {
//     std::vector<Vertex> vertices;
//     std::vector<unsigned int> indices;
//     std::vector<std::string> texturePaths;
// };

// class Model
// {
// public:
//     Model(const std::string& path);

//     const std::vector<Vertex>& GetVertices() const;
//     const std::vector<unsigned int>& GetIndices() const;
//     std::vector<MeshData> meshes;

// private:
//     std::vector<Vertex> vertices;
//     std::vector<unsigned int> indices;

//     void loadModel(const std::string& path);
//     void processNode(aiNode* node, const aiScene* scene);
//     void processMesh(aiMesh* mesh, const aiScene* scene);
// };


// struct Vertex
// {
//     glm::vec3 pos;
//     glm::vec3 normal;
//     glm::vec2 texCoord;
// };

// ---------------- Mesh Data ----------------
struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Textures*> texture;
};

// ---------------- Model Loader ----------------
class Model
{
public:
    Model(GLFWwindow* window, Program* program, const std::string& path);

    const std::vector<Mesh*>& getMeshes() const;

    void draw() const
    {
        for(Mesh* mesh : meshes) { mesh->draw(); }
    }

private:
    std::vector<Mesh*> meshes;
    GLFWwindow* window;
    Program* program;

    void loadModel(const std::string& path);
    void processNode(struct aiNode* node, const struct aiScene* scene);
    MeshData processMesh(struct aiMesh* mesh, const struct aiScene* scene);

    void loadMaterialTextures(struct aiMaterial* mat,
                              int type,
                              MeshData& meshData);
};