if(NOT TARGET GTest::gtest_main)
  find_package(GTest REQUIRED)
endif()

add_executable(project7_tests
  test_insert_in_order.cpp
  test_build_tree.cpp
  test_coder.cpp)
target_link_libraries(project7_tests PRIVATE huffman_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(project7_tests)

# Runs the program on data/abracadabra.txt and compares what it prints.
add_test(NAME AbracadabraOutput
  COMMAND ${CMAKE_COMMAND}
    -DAPP=$<TARGET_FILE:project7_app>
    -DINPUT=${PROJECT_SOURCE_DIR}/data/abracadabra.txt
    -DEXPECTED=${PROJECT_SOURCE_DIR}/data/expected_abracadabra_output.txt
    -P ${CMAKE_CURRENT_SOURCE_DIR}/compare_output.cmake)
