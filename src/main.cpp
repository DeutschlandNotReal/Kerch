#include "glm/ext/matrix_transform.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <Kerch.hpp>
#include <thread>

void init() {
    for (int i = 0; i < 100; i++) {
        Kerch::add_body({i, i, i}, {i, i, i}, i, i, i);
    }
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    Kerch::window = glfwCreateWindow(720, 480, "Kerch", nullptr, nullptr);
    glfwMakeContextCurrent(Kerch::window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glfwSwapInterval(0);
    glfwShowWindow(Kerch::window);
    glEnable(GL_DEPTH_TEST);

    Kerch::init_render();
    init();

    glfwSetWindowRefreshCallback(Kerch::window, [](auto){ Kerch::render(); });
    while (!glfwWindowShouldClose(Kerch::window)) {
        glfwPollEvents();
        Kerch::render();
        Kerch::camera.t = glm::lookAt((glm::vec3)Kerch::camera.t[3], (glm::vec3)Kerch::bodies[0].t, {0, 1, 0});

        std::this_thread::yield();
    }

    glfwTerminate();
    return -1;
}