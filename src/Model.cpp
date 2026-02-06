
#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "VertuxArrayBuffer.h"
#include "VertuxBuffer.h"
#include "IndexBuffer.h"
#include "Mesh.h"
#include "Model.h"


Model::Model(const std::string& path)
{
    loadModel(path);
    std::cout<<"Model loaded successfully with "
             << vertices.size() << " vertices and "
             << indices.size() << " indices."
             << std::endl;
}


const std::vector<Vertex>& Model::GetVertices() const
{
    return vertices;
}
const std::vector<unsigned int>& Model::GetIndices() const
{
    return indices;
}



void Model::loadModel(const std::string& path)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |     // convert to triangles
        aiProcess_GenNormals |      // ensure normals exist
        aiProcess_FlipUVs |         // GLTF usually needs this
        aiProcess_JoinIdenticalVertices
    );

    if (!scene || !scene->mRootNode)
    {
        std::cerr << "ASSIMP ERROR: "
                  << importer.GetErrorString()
                  << std::endl;
        return;
    }

    processNode(scene->mRootNode, scene);
}



void Model::processNode(aiNode* node, const aiScene* scene)
{
    // Process all meshes in this node
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        processMesh(mesh, scene);
    }

    // Process children recursively
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(node->mChildren[i], scene);
    }
}

void Model::processMesh(aiMesh* mesh, const aiScene* scene)
{
    // IMPORTANT: offset for multiple meshes
    unsigned int baseVertex = vertices.size();

    // --- Extract vertices ---
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex v{};

        v.pos = {
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        };

        if (mesh->HasNormals())
        {
            v.normal = {
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            };
        }

        if (mesh->mTextureCoords[0])
        {
            v.texCoord = {
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            };
        }

        vertices.push_back(v);
    }

    // --- Extract indices (THIS PART WAS MISSING) ---
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++)
        {
            indices.push_back(face.mIndices[j] + baseVertex);
        }
    }
}
