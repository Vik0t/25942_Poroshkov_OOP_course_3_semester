# set minimum cmake version
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

# project name and language
project(hello-proj VERSION 0.1.0 LANGUAGES CXX)

# установим значение переменной определяющей стандарт
set(CMAKE_CXX_STANDARD 17)
# установим обязательное соответствие стандарту
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# добавим статическую библиотеку
add_library(add STATIC add.hpp add.cpp)
add_library(modified_add STATIC modified_add.hpp modified_add.cpp)
# определим конечную цель - исполняемый файл


add_executable(test main.cpp)


# свяжем библиотеку с целью
target_link_libraries(test PUBLIC add)
target_link_libraries(test PUBLIC modified_add)