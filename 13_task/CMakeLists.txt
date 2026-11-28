cmake_minimum_required(VERSION 3.20)
project(thermometer_factory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(app main.cpp supplier.cpp supplier.hpp ../12_task/thermometer.cpp)
target_include_directories(app PRIVATE ../12_task)
