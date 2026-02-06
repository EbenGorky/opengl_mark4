
#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL

#include "VertuxArrayBuffer.h"
#include "VertuxBuffer.h"
#include "IndexBuffer.h"
#include "Mesh.h"

Mesh::Mesh(float* vertices, unsigned int vertSize, unsigned int* indices, unsigned int indexSize) {
    // Load mesh from file (implementation not shown)

    vertSize = vertSize;
    indexSize = indexSize;

    vao = new VertuxArrayBuffer();
	vbo = new VertuxBuffer();
	ibo = new IndexBuffer();

    vao->bind();
    vbo->bind();
	ibo->bind();

    vbo->bufferdata(vertSize, vertices, GL_STATIC_DRAW);
	ibo->bufferdata(indexSize , indices, GL_STATIC_DRAW);

    vao->float_VertexAttributePointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0 * sizeof(float)));
    vao->float_VertexAttributePointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
}
Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    // Load mesh from file (implementation not shown)

    // for (auto vertex : vertices) {
    //     std::cout << "Position: (" << vertex.pos.x << ", " << vertex.pos.y << ", " << vertex.pos.z << ") "
    //               << "Normal: (" << vertex.normal.x << ", " << vertex.normal.y << ", " << vertex.normal.z << ") "
    //               << "TexCoord: (" << vertex.texCoord.x << ", " << vertex.texCoord.y << ")" 
    //               << std::endl;
    // }

    vertSize = vertices.size() * sizeof(Vertex);
    indexSize = indices.size() * sizeof(unsigned int);

    vao = new VertuxArrayBuffer();
	vbo = new VertuxBuffer();
	ibo = new IndexBuffer();

    vao->bind();
    vbo->bind();
	ibo->bind();

    vbo->bufferdata(vertSize, vertices.data(), GL_STATIC_DRAW);
	ibo->bufferdata(indexSize , indices.data(), GL_STATIC_DRAW);

    vao->float_VertexAttributePointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(0 * sizeof(float)));
    vao->float_VertexAttributePointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
}
Mesh::~Mesh() {
    delete vao;
    delete vbo;
    delete ibo;
}

void Mesh::draw() {
    this->vao->bind();
    glDrawElements(GL_TRIANGLES, indexSize / sizeof(unsigned int), GL_UNSIGNED_INT, 0);
}