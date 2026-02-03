#include "inputManager.h"

InputManager::InputManager() = default;
InputManager::~InputManager() = default;

bool InputManager::Init(GLFWwindow* window) {
	m_window = window;
	return true;
}

bool InputManager::pressEscKey() {
	if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) return true;
	return false;
}