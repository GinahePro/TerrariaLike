cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 17)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG::Release>:Release>")
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG::Debug>:Debug>")
    project(TerrariaLike)
else()
    add_link_options(-static-libstdc++ -static-libgcc)
endif()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Raylib as static libraries" FORCE)
set(SHIPPING_BUILD OFF CACHE BOOL "Mark if this is a shipping build")

add_subdirectory(thirdparty/raylib)
add_subdirectory(thirdparty/imgui-docking)
add_subdirectory(thirdparty/rlImgui)

project(TerrariaLike)

add_executable(
    TerrariaLike
    "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/assetManager.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/gameMain.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/helper.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/map.cpp"
) 

target_link_libraries(
    TerrariaLike 
    PRIVATE 
    raylib_static
    imgui
    rlimgui
)

target_compile_definitions(TerrariaLike PRIVATE $<$<CONFIG:Debug>:DEBUG>)

if(SHIPPING_BUILD)
    target_compile_definitions(TerrariaLike PUBLIC RESSOURCES_PATH="./ressources/")
else()
    target_compile_definitions(TerrariaLike PUBLIC RESSOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/ressources/")
endif()

target_include_directories(
    TerrariaLike
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/"
)