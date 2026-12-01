cmake_minimum_required(VERSION 3.20)
project(car LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app main.cpp car.cpp car.hpp)
