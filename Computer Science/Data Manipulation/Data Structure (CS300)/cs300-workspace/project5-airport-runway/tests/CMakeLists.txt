add_executable(project5_array_queue_tests
    ArrayQueueTest.cpp
)

target_include_directories(project5_array_queue_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
)

target_link_libraries(project5_array_queue_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(project5_array_queue_tests)

add_executable(project5_airport_tests
    AirportTest.cpp
)

target_link_libraries(project5_airport_tests PRIVATE
    project5_airport_runway
    GTest::gtest_main
)

gtest_discover_tests(project5_airport_tests)
