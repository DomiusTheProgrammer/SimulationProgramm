cmake_minimum_required(VERSION 3.25)

set(GH_BASE "https://github.com")

# Erzwingt deine Toolchain von der SSD (falls gesetzt)
if(DEFINED ENV{NINJA})
    set(CMAKE_MAKE_PROGRAM "$ENV{NINJA}" CACHE FILEPATH "" FORCE)
endif()
if(DEFINED ENV{CLANGC})
    set(CMAKE_C_COMPILER "$ENV{CLANGC}" CACHE FILEPATH "" FORCE)
endif()
if(DEFINED ENV{CLANGCXX})
    set(CMAKE_CXX_COMPILER "$ENV{CLANGCXX}" CACHE FILEPATH "" FORCE)
endif()

project(SimulationProgram LANGUAGES C CXX)

include(FetchContent)

# 1. raylib (raysan5)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY "${GH_BASE}/raysan5/raylib.git"
    GIT_TAG        5.5
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

# 2. Dear ImGui (ocornut)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY "${GH_BASE}/ocornut/imgui.git"
    GIT_TAG        master
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

# 3. rlImGui (raylib-extras)
FetchContent_Declare(
    rlimgui
    GIT_REPOSITORY "${GH_BASE}/raylib-extras/rlImGui.git"
    GIT_TAG        main
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(rlimgui)

# 4. ImGui + rlImGui als statische Bibliothek bauen
add_library(rlimgui_lib STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)

target_include_directories(rlimgui_lib SYSTEM PUBLIC
    ${imgui_SOURCE_DIR}
    ${rlimgui_SOURCE_DIR}
)
target_link_libraries(rlimgui_lib PUBLIC raylib)

# 5. Dein Executable konfigurieren
add_executable(SimulationProgram
    src/main.cpp
    src/physic.cpp
    src/window.cpp
)

target_include_directories(SimulationProgram PRIVATE
    include
)

target_compile_features(SimulationProgram PRIVATE cxx_std_23)

# 6. Alles miteinander verknüpfen
target_link_libraries(SimulationProgram PRIVATE
    raylib
    rlimgui_lib
)

if(WIN32)
    target_link_libraries(SimulationProgram PRIVATE winmm gdi32 opengl32)
endif()
