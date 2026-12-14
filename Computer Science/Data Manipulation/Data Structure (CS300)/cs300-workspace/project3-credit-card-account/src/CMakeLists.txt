add_library(project3_credit_card_account STATIC
    CrediCardAccount.cpp
    Transaction.cpp
)

target_include_directories(project3_credit_card_account PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(project3_credit_card_account_app
    CreditCardAccount_main.cpp
)

target_link_libraries(project3_credit_card_account_app PRIVATE
    project3_credit_card_account
)
