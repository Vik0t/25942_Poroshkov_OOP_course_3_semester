cmake_minimum_required(VERSION 3.20)
project(temperature_tracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

FetchContent_MakeAvailable(googletest)


add_library(class STATIC class.hpp class.cpp weatherStation.hpp weatherStation.cpp)
add_library(manufacturer STATIC manufacturer.hpp manufacturer.cpp)
add_library(tuner STATIC tuner.hpp tuner.cpp)
target_link_libraries(manufacturer PUBLIC class)
target_link_libraries(tuner PUBLIC class)
add_executable(app main.cpp)
target_include_directories(class PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(app PRIVATE class manufacturer tuner)

include(GoogleTest)
add_executable(unit_tests tests.cpp)

target_link_libraries(unit_tests PRIVATE
    class
    manufacturer
    tuner
    GTest::gtest_main
)

enable_testing()
gtest_discover_tests(unit_tests)
