add_executable(project4_summation_timer_tests
    test_OneToNSumCalculator.cpp
)

target_link_libraries(project4_summation_timer_tests PRIVATE
    project4_summation_timer
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(project4_summation_timer_tests)
