# set minimum cmake version
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

# project name and language
project(hello-proj VERSION 0.1.0 LANGUAGES CXX)

include(GoogleTest)
add_executable(unit_tests test.cpp)

target_link_libraries(unit_tests PRIVATE
    add
    modified_add
    GTest::gtest_main
)

gtest_discover_tests(unit_tests)