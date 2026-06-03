#include <cstdio>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <Kerch.hpp>
#include <glm/glm.hpp>

using namespace glm;

void float_attribute(int i, int o, int l, int divisor) {
    glVertexAttribFormat(i, l, GL_FLOAT, false, o * 4);
    glVertexAttribBinding(0, divisor);
    glEnableVertexAttribArray(i);
}

GLuint load_shader(const char* src, const char* title, GLenum T) {
    GLuint shader = glCreateShader(T);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success) {
        char log[4096];
        glGetShaderInfoLog(shader, 4096, nullptr, log);
        printf("\033[31mShader '%s' failed to compile:\n%s\n\033[0m", title, log);
    }
    return shader;
}

GLuint load_program(std::initializer_list<GLuint> shaders) {
    GLuint program(glCreateProgram());
    for (GLuint s : shaders) glAttachShader(program, s);
    glLinkProgram(program);
    for (GLuint s : shaders) glDeleteShader(s);
    return program;
}

void Kerch::init_render() {
    glGenVertexArrays(1, &Kerch::VAO);
    float_attribute(0, 0, 3, 0); // vertex (x, y, z)
    float_attribute(1, 3, 4, 1); // body transform (x, y, z, scale)
    float_attribute(2, 7, 4, 1); // body colour (r, g, b, a)

    Kerch::shader = load_program({
        load_shader(
        "\n #version 430"
        "\n in (layout = 0) vec3 p; "
        "\n in (layout = 1) vec4 t; "
        "\n in (layout = 2) vec4 c; "
        "\n in uniform mat4 VP;"
        "\n out vec4 cout; "
        "\n"
        "\n void main(){"
        "\n     gl_Position = vec4(p * t.z + t.xyz, 1.0) * VP; "
        "\n     cout = c; "
        "\n }",
        "vertex", GL_VERTEX_SHADER),
        load_shader(
            "\n #version 430"
            "\n in vec3 cout; "
            "\n out vec4 fragColor; "
            "\n void main() { fragColor = cout; }",
            "fragment", GL_FRAGMENT_SHADER
        )
    });

    Kerch::atom_mesh = KMesh({
        {-1, 0, -1},
        { 1, 0, -1},
        { 1, 0,  1},
        {-1, 0,  1},
        { 0, 1,  0},
        { 0,-1,  0},
    },{
        0, 1, 4,
        1, 2, 4,
        2, 3, 4,
        3, 0, 4,
        1, 0, 5,
        2, 1, 5,
        3, 2, 5,
        0, 3, 5,
    });
}

void KMesh::load() {
    glGenBuffers(3, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices * sizeof(vec3), vertex, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, EBO);
    glBufferData(GL_ARRAY_BUFFER, indices * sizeof(ushort), index, GL_STATIC_DRAW);
}

void KMesh::unload() {
    glDeleteBuffers(3, &VBO);
    VBO = EBO = IBO = 0;
}

void Kerch::render() {
    glClearColor(.2, .2, .2, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int width, height;
    glfwGetWindowSize(Kerch::window, &width, &height);
    glViewport(0, 0, width, height);
    glUseProgram(Kerch::shader);
    glUniformMatrix4fv(3, 1, false, &Kerch::camera.VP((float)width / (float)height)[0][0]);

    KMesh& mesh = Kerch::atom_mesh;
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.IBO);
    glBufferData(GL_ARRAY_BUFFER, Kerch::bodies.size() * sizeof(Kerch::bodies), Kerch::bodies.begin(), GL_DYNAMIC_DRAW);
    glBindVertexBuffer(0, mesh.VBO, 0, sizeof(vec3));
    glBindVertexBuffer(1, mesh.IBO, 0, sizeof(Kerch::Body));

    glDrawElementsInstanced(GL_TRIANGLES, mesh.indices, GL_UNSIGNED_SHORT, 0, Kerch::bodies.size());
    
    glfwSwapBuffers(Kerch::window);
}