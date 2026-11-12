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


add_library(class STATIC class.hpp class.cpp exceptions.hpp)
add_executable(app main.cpp)
target_include_directories(class PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(app PRIVATE class)

add_executable(containers_demo main2.cpp)
target_link_libraries(containers_demo PRIVATE class)

add_executable(lifetime_demo main3.cpp)
target_link_libraries(lifetime_demo PRIVATE class)

add_library(temperature_tracker_non_template STATIC
    non_template/class.hpp
    non_template/class.cpp
    exceptions.hpp
)
add_executable(non_template_demo non_template/main.cpp)
target_link_libraries(non_template_demo PRIVATE temperature_tracker_non_template)

include(GoogleTest)
add_executable(unit_tests tests.cpp)

target_link_libraries(unit_tests PRIVATE
    class
    GTest::gtest_main
)

enable_testing()
gtest_discover_tests(unit_tests)
