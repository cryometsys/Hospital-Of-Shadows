#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

class InputManager {
public:
	InputManager();
	~InputManager();

	bool Init(GLFWwindow* window);

	bool pressEscKey();

private:
	GLFWwindow* m_window = nullptr;
};
