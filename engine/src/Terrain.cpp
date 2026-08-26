#include <engine/graphics/Terrain.hpp>
#include <glad/glad.h>

namespace engine::graphics {

Terrain::Terrain(float size, float tex_repeat) {
    float vertices[] = {
            -size, 0.0f, -size, 0.0f, 1.0f, 0.0f, 0.0f, tex_repeat,
            -size, 0.0f, size, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
            size, 0.0f, size, 0.0f, 1.0f, 0.0f, tex_repeat, 0.0f,
            size, 0.0f, -size, 0.0f, 1.0f, 0.0f, tex_repeat, tex_repeat
    };

    unsigned int indices[] = {
            0, 1, 2,
            0, 2, 3
    };

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void *>(6 * sizeof(float)));

    glBindVertexArray(0);
}

Terrain::~Terrain() {
    if (m_vao != 0)
        glDeleteVertexArrays(1, &m_vao);
    if (m_vbo != 0)
        glDeleteBuffers(1, &m_vbo);
    if (m_ebo != 0)
        glDeleteBuffers(1, &m_ebo);
}

void Terrain::draw() {
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

}