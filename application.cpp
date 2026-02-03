#include "Application.h"

std::vector<glm::vec3> tablePositions = {
    glm::vec3(-0.25f, -0.4f, -0.25f), // back-left
    glm::vec3(0.25f, -0.4f, -0.25f), // back-right
    glm::vec3(-0.25f, -0.4f,  0.25f), // front-left
    glm::vec3(0.25f, -0.4f,  0.25f)  // front-right
};

Application::Application() = default;

bool Application::Init() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(1200, 800, "Hospital of Shadows", nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        return false;
    }

    glViewport(0, 0, 1200, 800);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);

    m_isRunning = true;

    room.setValues({ 0.0f, 0.0f, 0.0f }, { 6.0f, 3.0f, 4.0f });
	inputManager.Init(m_window);

    if (!renderer.Init()) return false;

    return true;
}

void Application::Run() {
    while (!glfwWindowShouldClose(m_window) && m_isRunning) {
        ProcessInput();
        Update();
        Render();

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
    Shutdown();
}

void Application::Render() {
    glClearColor(0.5f, 0.3f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    renderer.DrawRoom(room.GetPosition(), room.GetSize());
    // Draw tables
    for (const auto& pos : tablePositions) {
        renderer.DrawTable(pos, { 0.5f, 0.5f, 0.5f });
    }
}

void Application::Shutdown() {
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Application::ProcessInput() {
    if (inputManager.pressEscKey()) m_isRunning = false;
}

void Application::Update() {
}