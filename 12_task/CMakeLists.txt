cmake_minimum_required(VERSION 3.20)
project(thermometer_polymorphism LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app main.cpp thermometer.cpp thermometer.hpp)

find_package(Doxygen QUIET)
if(Doxygen_FOUND)
    set(DOXYGEN_PROJECT_NAME "Thermometer hierarchy")
    set(DOXYGEN_OUTPUT_DIRECTORY docs)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_HAVE_DOT NO)
    doxygen_add_docs(documentation thermometer.hpp thermometer.dox)
endif()
