include(GoogleTest)
add_executable(unit_tests test.cpp)
target_link_libraries(unit_tests PRIVATE arithmetic GTest::gtest_main)
gtest_discover_tests(unit_tests)

add_executable(failure_demo failure_demo.cpp)
target_link_libraries(failure_demo PRIVATE GTest::gtest_main)
