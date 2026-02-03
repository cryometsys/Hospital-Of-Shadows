#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool Init();
    void DrawRoom(const glm::vec3& position, const glm::vec3& size);
    void DrawTable(const glm::vec3& position, const glm::vec3& scale = glm::vec3(0.1f));

    void Shutdown();

private:
    bool CreateRoomMesh();

    unsigned int m_roomVAO = 0;
    unsigned int m_roomVBO = 0;
    unsigned int m_roomEBO = 0;

    std::unique_ptr<Shader> m_shader;
};