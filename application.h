#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "room.h"
#include "renderer.h"
#include "inputManager.h"

class Application {
public:
    Application();
    //~Application();

    bool Init();
    void Run();
    void Shutdown();

private:
    void ProcessInput();
    void Render();
    void Update();

    GLFWwindow* m_window = nullptr;
    bool m_isRunning = false;

    Room room;
    Renderer renderer;

    InputManager inputManager;
};