cmake_minimum_required(VERSION 3.20)
project(uniqueEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output organizado
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Dependências
include(FetchContent)

# GLAD
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        658f48e72aee3c6582e80b05ac0f8787a64fe6bb # v2.0.6
)

FetchContent_MakeAvailable(glad)

# gera GL Core 4.3
include(${glad_SOURCE_DIR}/cmake/GladConfig.cmake)
glad_add_library(glad_gl_core_43 STATIC REPRODUCIBLE
    API gl:core=4.3
)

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
    GIT_TAG 0af55ccecd98d4e5a8d1fad7de25ba429d60e863
)
FetchContent_MakeAvailable(glm)

# Biblioteca 
add_library(unique STATIC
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

    tests/gameTest.cpp
)

# Includes da ENGINE
target_include_directories(unique PUBLIC 
    "${CMAKE_SOURCE_DIR}/include"
)

# Linkagem
target_link_libraries(unique
    PUBLIC
        glad_gl_core_43
        glfw
        glm::glm
)

if (WIN32)
    target_link_libraries(unique PRIVATE opengl32)
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(unique PRIVATE OpenGL::GL)
endif()

install(TARGETS unique DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)

# Copiar assets
function(unique_setup_game TARGET_NAME)
    # Linka a engine ao jogo do usuário
    target_link_libraries(${TARGET_NAME} PRIVATE unique)

    # Copia os assets da engine para a pasta do executável do jogo
    add_custom_command(
        TARGET ${TARGET_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${TARGET_NAME}>/assets"
        COMMENT "Copiando assets da UniqueEngine para o diretorio do jogo..."
    )
endfunction()

# Testes
add_executable(sandbox tests/sandbox.cpp)
unique_setup_game(sandbox)