cmake_minimum_required(VERSION 3.22)

project(CloudMGL_Server LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies
find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

# SDL3
include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.8
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

# Server executable
add_executable(smgl_server
    src/main.cpp
    src/camera.cpp
    src/context.cpp
    src/entity.cpp
    src/frame_buffer.cpp
    src/frame_encoder.cpp
    src/input.cpp
    src/input_rec.cpp
    src/material.cpp
    src/mesh.cpp
    src/model.cpp
    src/plcli.cpp
    src/renderer.cpp
    src/stb.cpp
    src/texture.cpp

    external/glad/src/glad.c
)

# Include directories
target_include_directories(smgl_server PRIVATE
    header
    external/glad/include
    external/glm
    external/stb

    ../shared
    ../external/boost
)

# Link dependencies
target_link_libraries(smgl_server PRIVATE
    SDL3::SDL3
    OpenGL::GL
    Threads::Threads
    ${CMAKE_DL_LIBS}
)