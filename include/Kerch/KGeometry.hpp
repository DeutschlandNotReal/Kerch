#pragma once 
#include <Kerch/KArray.hpp>
#include <glm/vec3.hpp>
#include <initializer_list>

using ushort = unsigned short;
// generic static mesh...

namespace Kerch { void render(); }

class KMesh {
    friend void Kerch::render();
    uint VBO, EBO, IBO;

    public:
        glm::vec3* vertex{nullptr}; ushort vertices{0};
        ushort* index{nullptr}; ushort indices{0};

        KMesh() = default;
        KMesh(std::initializer_list<glm::vec3> V, std::initializer_list<ushort> I) {
            vertices = V.size();
            vertex = new glm::vec3[vertices];
            KCopy(vertex, V.begin(), vertices);

            indices = I.size();
            index = new ushort[indices];
            KCopy(index, I.begin(), indices);
        }

        void load();
        void unload();
};