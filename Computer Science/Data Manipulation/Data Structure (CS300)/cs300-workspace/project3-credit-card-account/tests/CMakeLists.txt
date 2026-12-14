add_executable(project3_credit_card_account_tests
    test_CreditCardAccount.cpp
)

target_link_libraries(project3_credit_card_account_tests PRIVATE
    project3_credit_card_account
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(project3_credit_card_account_tests)
