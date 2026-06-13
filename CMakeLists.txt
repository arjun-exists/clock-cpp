cmake_minimum_required(VERSION 3.16)
project(clock CXX)

# C++20 — needed for std::format and chrono::floor
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Emit compile_commands.json so clangd/Neovim resolves SDL3 headers automatically
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)

add_executable(clock main.cpp)
target_link_libraries(clock PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
