#pragma once

#include "glm/ext/matrix_clip_space.hpp"
#include <glm/glm.hpp>

struct KCamera {
    float fov{glm::radians(75.f)}, n{.1}, f{100};

    glm::mat4 t;
    glm::mat4 VP(float aspect) const {
        const glm::mat4 proj = glm::perspective(fov, aspect, n, f);
        const glm::mat4 view = glm::inverse(t);

        return proj * view;
    }
};