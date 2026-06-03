#pragma once
#include "Kerch/KGeometry.hpp"
#include <GLFW/glfw3.h>
#include <Kerch/KArray.hpp>
#include <Kerch/KCamera.hpp>
#include <glm/vec4.hpp>

namespace Kerch {
    inline GLFWwindow* window{nullptr};
    
    extern void init_render();
    extern void render();
    extern void physics(double dt);

    enum class MouseButton { left, right, middle };
    enum class InputAction { down, up };

    extern void mouse_input(MouseButton button, InputAction action);
    extern void mouse_move(double dx, double dy);
    extern void key_input(int key, InputAction action);

    extern bool mouse_down(MouseButton button);
    extern bool key_down(int key);

    inline uint VAO{0}, shader{0};

    struct alignas(32) Body { glm::vec4 t, col; };
    struct BMeta { char type; float charge; };

    inline KArray<Body> bodies;
    inline KArray<BMeta> bmeta;
    inline KCamera camera;

    inline KMesh atom_mesh;

    extern void add_body(glm::vec3 p, glm::vec3 col, float size, float charge, char type);
}