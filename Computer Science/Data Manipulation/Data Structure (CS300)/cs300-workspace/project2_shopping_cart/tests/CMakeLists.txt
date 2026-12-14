add_executable(project2_shopping_cart_tests
    shopping_cart_test.cpp
)

target_link_libraries(project2_shopping_cart_tests PRIVATE
    project2_shopping_cart
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(project2_shopping_cart_tests)
