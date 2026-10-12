# set minimum cmake version
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

# project name and language
project(hello-proj VERSION 0.1.0 LANGUAGES CXX)

add_library(add INTERFACE)

target_include_directories(add INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(modified_add INTERFACE)

target_include_directories(modified_add INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

#add_library(add STATIC add.hpp add.cpp)
#add_library(modified_add STATIC modified_add.hpp modified_add.cpp)

#target_include_directories(add PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
#target_include_directories(modified_add PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})