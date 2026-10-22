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

add_executable(app main.cpp)
target_link_libraries(app PRIVATE GTest::gtest)



enable_testing()
add_test(NAME temperature_tracker_tests COMMAND app)
