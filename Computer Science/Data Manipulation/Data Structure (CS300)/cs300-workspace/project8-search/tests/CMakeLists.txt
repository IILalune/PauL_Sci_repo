if(NOT TARGET GTest::gtest_main)
  find_package(GTest REQUIRED)
endif()

add_executable(project8_tests
  test_hash_code.cpp
  test_hashed_map.cpp
  test_posting_list.cpp
  test_search_engine.cpp
  test_text_io.cpp
  additional_tests.cpp)
target_link_libraries(project8_tests PRIVATE search_lib GTest::gtest_main)
target_compile_definitions(project8_tests PRIVATE
  DATA_DIR="${PROJECT_SOURCE_DIR}/data")

include(GoogleTest)
gtest_discover_tests(project8_tests)

# Runs the program on data/cards with three queries and compares what it prints.
add_test(NAME CardsOutput
  COMMAND ${CMAKE_COMMAND}
    -DAPP=$<TARGET_FILE:project8_app>
    -DINPUT=${PROJECT_SOURCE_DIR}/data/cards
    "-DQUERIES=hash table|stack queue|zebra"
    -DEXPECTED=${PROJECT_SOURCE_DIR}/data/expected_cards_output.txt
    -P ${CMAKE_CURRENT_SOURCE_DIR}/compare_output.cmake)
