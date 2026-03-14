cmake_minimum_required(VERSION 3.20)
project(Ludo VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Options ──────────────────────────────────────────────────────────────────
option(LUDO_DEBUG_UI  "Enable ImGui debug overlay (debug builds)"  ON)
option(LUDO_ASAN      "Enable AddressSanitizer (GCC/Clang only)"  OFF)

# ── Dependencies via FetchContent ─────────────────────────────────────────────
include(FetchContent)

# GLFW
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.3.8
    GIT_SHALLOW    TRUE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# GLM
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        0.9.9.8
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(glm)

# Dear ImGui
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.89.9
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(imgui)

# nlohmann/json
FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.2
    GIT_SHALLOW    TRUE)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(json)

# stb (single-header libraries)
FetchContent_Declare(stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG        master
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(stb)

# ── Dear ImGui static library ────────────────────────────────────────────────
add_library(imgui_lib STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui_lib PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui_lib PUBLIC glfw)

# ── glad (bundled, pre-generated for OpenGL 3.3 Core) ────────────────────────
add_library(glad STATIC
    third_party/glad/src/glad.c)
target_include_directories(glad PUBLIC
    third_party/glad/include)

# ── Source files ──────────────────────────────────────────────────────────────
set(LUDO_SOURCES
    src/main.cpp
    src/Application.cpp
    src/core/Board.cpp
    src/core/Piece.cpp
    src/core/Player.cpp
    src/core/Dice.cpp
    src/core/GameRules.cpp
    src/core/Game.cpp
    src/core/GameSave.cpp
    src/ai/AIController.cpp
    src/render/Shader.cpp
    src/render/Camera.cpp
    src/render/Mesh.cpp
    src/render/Texture.cpp
    src/render/Renderer.cpp
    src/input/InputManager.cpp
    src/ui/GameUI.cpp
    src/ui/DebugUI.cpp)

add_executable(Ludo ${LUDO_SOURCES})

target_include_directories(Ludo PRIVATE
    src
    ${stb_SOURCE_DIR}
    third_party/glad/include)

target_link_libraries(Ludo PRIVATE
    glad
    glfw
    glm
    nlohmann_json::nlohmann_json
    imgui_lib)

# OpenGL
find_package(OpenGL REQUIRED)
target_link_libraries(Ludo PRIVATE OpenGL::GL)

# Platform-specific
if(WIN32)
    target_compile_definitions(Ludo PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    target_link_libraries(Ludo PRIVATE opengl32)
elseif(APPLE)
    target_link_libraries(Ludo PRIVATE "-framework OpenGL" "-framework Cocoa"
                                        "-framework IOKit" "-framework CoreVideo")
elseif(UNIX)
    target_link_libraries(Ludo PRIVATE dl)
endif()

# Debug UI macro
if(LUDO_DEBUG_UI)
    target_compile_definitions(Ludo PRIVATE LUDO_DEBUG)
endif()

# ASAN
if(LUDO_ASAN AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
    target_compile_options(Ludo PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(Ludo PRIVATE -fsanitize=address)
endif()

# Copy shaders next to the executable after build
add_custom_command(TARGET Ludo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Ludo>/assets
    COMMENT "Copying assets...")

# Install
install(TARGETS Ludo DESTINATION bin)
install(DIRECTORY assets/ DESTINATION bin/assets)
