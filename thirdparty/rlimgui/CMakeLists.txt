cmake_minimum_required(VERSION 3.12)

project(rlimgui)

add_library(rlimgui)
target_sources(
    rlimgui 
    PRIVATE 
    "rlimgui/rlImGui.cpp"
    "rlimgui/rlImGui.h"
)

target_include_directories(rlimgui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/rlimgui/")
target_link_libraries(
    rlimgui 
    PUBLIC 
    imgui 
    raylib_static
)