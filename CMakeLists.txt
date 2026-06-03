cmake_minimum_required(VERSION 3.25)
project(Kerch LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(${CMAKE_SOURCE_DIR}/lib/glfw)

find_package(OpenGL REQUIRED)

file(GLOB_RECURSE src CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

add_executable(Kerch
    ${src}
    ${CMAKE_SOURCE_DIR}/lib/glad/src/glad.c
)

target_compile_features(Kerch PRIVATE cxx_std_20)

target_include_directories(Kerch PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/glfw/include
    ${CMAKE_SOURCE_DIR}/lib/glad/include
    ${CMAKE_SOURCE_DIR}/lib/glm
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(Kerch PRIVATE glfw OpenGL::GL)

target_link_options(Kerch PRIVATE -mconsole)
set_target_properties(Kerch PROPERTIES WIN32_EXECUTABLE FALSE)