cmake_minimum_required(VERSION 3.16)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


project(vk-renderer)

find_package(SDL3 REQUIRED)
find_package(Vulkan REQUIRED)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.c src/*.cpp)
add_executable(vk-renderer ${SOURCES})
target_include_directories(vk-renderer PRIVATE include)
target_precompile_headers(vk-renderer PRIVATE include/stl.hpp include/vk.hpp)
target_link_libraries(vk-renderer PRIVATE SDL3::SDL3 Vulkan::Vulkan)
