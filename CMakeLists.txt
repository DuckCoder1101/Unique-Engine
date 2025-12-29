cmake_minimum_required(VERSION 3.20)
project(VoxelEngine LANGUAGES C CXX)

set(OUTPUT_DIR "${CMAKE_SOURCE_DIR}/out")
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${OUTPUT_DIR}")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# --- Dependências Externas ---

include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.9
)
FetchContent_MakeAvailable(glfw)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 0af55ccecd98d4e5a8d1fad7de25ba429d60e863 # 1.0.1
)
FetchContent_MakeAvailable(glm)

# OpenGL
find_package(OpenGL REQUIRED)

# GLAD (Local)
add_library(glad STATIC
    lib/glad/src/glad.c
)
target_include_directories(glad PUBLIC
    lib/glad/include
)

# --- Executável e Fontes ---

# Força todos os binários (.exe) para uma pasta 'bin' dentro da sua pasta de build
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(voxel
    src/main.cpp
    
    src/core/time.cpp
    src/core/application.cpp
    src/core/window.cpp
    
    src/graphics/renderer.cpp
    src/graphics/mesh.cpp

    src/resources/resourceManager.cpp

    src/scene/camera.cpp
    src/scene/gameObject.cpp
    src/scene/scene.cpp
    
    src/components/transform.cpp

    src/tests/gameTest.cpp
)

target_include_directories(voxel PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/include
)

# --- Links de Bibliotecas ---\

target_link_libraries(voxel
    PRIVATE
        glfw
        glad
        glm::glm
        OpenGL::GL
)

# Windows fix
if (WIN32)
    target_link_libraries(voxel PRIVATE opengl32)
endif()

# --- Assets ---

add_custom_command(
    TARGET voxel
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:voxel>/assets
)