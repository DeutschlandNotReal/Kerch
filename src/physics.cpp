#include <Kerch.hpp>
using namespace glm;

void Kerch::add_body(vec3 p, vec3 col, float size, float charge, char type) {
    Kerch::bodies.push({{p, size}, {col, 1}});
    Kerch::bmeta.push({type, charge});
}