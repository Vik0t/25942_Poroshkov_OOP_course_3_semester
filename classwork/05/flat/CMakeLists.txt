cmake_minimum_required(VERSION 3.20)
project(oop05_flat LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(arithmetic STATIC add.hpp add.cpp)
add_executable(app main.cpp)
target_link_libraries(app PRIVATE arithmetic)
