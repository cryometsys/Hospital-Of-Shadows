#pragma once
#include <glm/glm.hpp>

class Room {
public:
    Room();
    //Room(glm::vec3 position, glm::vec3 size);
    ~Room();

    bool setValues(glm::vec3 position, glm::vec3 size);
    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetSize() const { return m_size; }

private:
    glm::vec3 m_position;
    glm::vec3 m_size;
};