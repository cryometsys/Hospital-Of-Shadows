#include "renderer.h"

namespace {
    const float roomVertices[] = {
        // Floor (y = -0.5)
        -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,  // 0: BL
         0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,   // 1: BR
         0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f,   // 2: FR
        -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.0f,  // 3: FL

        // Front wall (z = +0.5)
        -0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,  // 4: BL
        -0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,  // 5: TL
         0.5f,  0.5f,  0.5f, 0.0f, 1.0f, 0.0f,  // 6: TR
         0.5f, -0.5f,  0.5f, 0.0f, 1.0f, 0.0f,  // 7: BR

         // Back wall (z = -0.5)
          0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // 8: BR
          0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // 9: TR
         -0.5f,  0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // 10: TL
         -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // 11: BL

         // Left wall (x = -0.5)
         -0.5f, -0.5f,  0.5f, 1.0f, 0.0f, 0.5f,  // 12: FBL
         -0.5f,  0.5f,  0.5f, 1.0f, 0.0f, 0.5f,  // 13: FTL
         -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, 0.5f,  // 14: BTL
         -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.5f,  // 15: BBL

         // Right wall (x = +0.5)
          0.5f, -0.5f, -0.5f, 0.2f, 0.3f, 0.4f,  // 16: BBR
          0.5f,  0.5f, -0.5f, 0.2f, 0.3f, 0.4f,  // 17: BTR
          0.5f,  0.5f,  0.5f, 0.2f, 0.3f, 0.4f,  // 18: FTR
          0.5f, -0.5f,  0.5f, 0.2f, 0.3f, 0.4f,  // 19: FBR
    };

    const unsigned int roomIndices[] = {
        // Floor
        0, 1, 2,
        0, 2, 3,

        // Front wall
        4, 6, 5,
        4, 7, 6,

        // Back wall
        8, 10, 9,
        8, 11, 10,

        // Left wall
        12, 13, 15,
        15, 13, 14,

        // Right wall
        16, 17, 18,
        16, 18, 19,
    };
}

Renderer::Renderer() = default;

Renderer::~Renderer() = default;

bool Renderer::Init() {
    m_shader = std::make_unique<Shader>("vertexShader.vs", "fragShader.fs");
    return CreateRoomMesh();
}

bool Renderer::CreateRoomMesh() {
    glGenVertexArrays(1, &m_roomVAO);
    glGenBuffers(1, &m_roomVBO);
    glGenBuffers(1, &m_roomEBO);

    glBindVertexArray(m_roomVAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_roomVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(roomVertices), roomVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_roomEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(roomIndices), roomIndices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    
    glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    return true;
}

void Renderer::DrawRoom(const glm::vec3& position, const glm::vec3& size) {

    m_shader->use();

    glm::vec3 eye = glm::vec3(5.0f, 5.0f, 8.0f);
    glm::vec3 center = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::mat4 view = glm::lookAt(eye, center, up);

    glm::mat4 proj = glm::perspective(glm::radians(45.0f), 1200.0f / 800.0f, 0.1f, 100.0f);
    m_shader->setMat4("view", view);
    m_shader->setMat4("projection", proj);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, size);

	model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.0f));

    m_shader->setMat4("model", model);

    glBindVertexArray(m_roomVAO);
    glDrawElements(GL_TRIANGLES, 30, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer::DrawTable(const glm::vec3& position, const glm::vec3& scale) {
    m_shader->use();

    // Reuse same view/proj as room (or pass them in later)
    glm::mat4 view = glm::lookAt(glm::vec3(5.0f, 5.0f, 8.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), 1200.0f / 800.0f, 0.1f, 100.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, scale);
    model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.0f));

    m_shader->setMat4("model", model);
    m_shader->setMat4("view", view);
    m_shader->setMat4("proj", proj);

    // Use same VAO as room (since same cube geometry)
    glBindVertexArray(m_roomVAO);
    glDrawElements(GL_TRIANGLES, 30, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Renderer::Shutdown() {
    glDeleteVertexArrays(1, &m_roomVAO);
    glDeleteBuffers(1, &m_roomVBO);
	glDeleteBuffers(1, &m_roomEBO);
}