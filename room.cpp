#include "room.h"

Room::Room() : m_position(glm::vec3(0.0f)), m_size(glm::vec3(1.0f)) {}

//Room::Room(glm::vec3 position, glm::vec3 size) : m_position(position), m_size(size) {}

bool Room::setValues(glm::vec3 position, glm::vec3 size) {
    m_position = position;
    m_size = size;
    return true;
}

Room::~Room() = default;