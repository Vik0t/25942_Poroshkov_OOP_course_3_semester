add_library(arithmetic STATIC add.hpp add.cpp)
target_include_directories(arithmetic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
