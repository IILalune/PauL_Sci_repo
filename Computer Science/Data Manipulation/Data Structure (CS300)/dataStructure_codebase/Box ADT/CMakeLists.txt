
add_executable(boxMain src/boxMain.cpp)
target_include_directories(boxMain PRIVATE src)

add_executable(boxTest test/boxTest.cpp)
target_include_directories(boxTest PRIVATE src)
target_link_libraries(boxTest PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(boxTest)