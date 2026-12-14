add_executable(project1_clock_tests
    clock_test.cpp
)

target_link_libraries(project1_clock_tests PRIVATE
    project1_clock
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(project1_clock_tests)