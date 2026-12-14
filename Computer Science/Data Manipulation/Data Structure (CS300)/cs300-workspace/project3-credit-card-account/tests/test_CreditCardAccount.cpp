#include <gtest/gtest.h>
#include "CreditCardAccount.h"
#include "Transaction.h"


TEST(CreditCardAccountTest, NewAccount) {
    CreditCardAccount account("Paul", 1234);

    EXPECT_DOUBLE_EQ(account.getBalance(), 0.0);
    EXPECT_EQ(account.getTransactions().size(), 0);
}


TEST(CreditCardAccountTest, PurchaseIncreasesBalance) {
    CreditCardAccount account("Paul", 1234);

    account.purchase(100.00);

    EXPECT_DOUBLE_EQ(account.getBalance(), 100.00);
}


TEST(CreditCardAccountTest, CreditDecreasesBalance) {
    CreditCardAccount account("Paul", 1234);

    account.purchase(100.00);
    account.credit(30.00);

    EXPECT_DOUBLE_EQ(account.getBalance(), 70.00);
}


TEST(CreditCardAccountTest, TransactionsStoring) {
    CreditCardAccount account("Paul", 1234);

    account.purchase(100.00);
    account.credit(30.00);
    account.purchase(50.00);

    std::vector<Transaction> transactions = account.getTransactions();

    EXPECT_EQ(transactions.size(), 3);
}


TEST(CreditCardAccountTest, CopyConstructorMakesIndependentCopy) {
    CreditCardAccount account1("Paul", 1234);

    account1.purchase(100.00);
    account1.credit(20.00);

    CreditCardAccount account2 = account1;

    EXPECT_DOUBLE_EQ(account1.getBalance(), 80.00);
    EXPECT_DOUBLE_EQ(account2.getBalance(), 80.00);

    // Change only the copied account
    account2.purchase(50.00);

    EXPECT_DOUBLE_EQ(account1.getBalance(), 80.00);
    EXPECT_DOUBLE_EQ(account2.getBalance(), 130.00);
}


TEST(CreditCardAccountTest, AssignmentOperatorMakesIndependentCopy) {
    CreditCardAccount account1("Paul", 1234);
    CreditCardAccount account2("Other", 5678);

    account1.purchase(100.00);
    account1.credit(25.00);

    account2 = account1;

    EXPECT_DOUBLE_EQ(account1.getBalance(), 75.00);
    EXPECT_DOUBLE_EQ(account2.getBalance(), 75.00);

    account2.purchase(50.00);

    EXPECT_DOUBLE_EQ(account1.getBalance(), 75.00);
    EXPECT_DOUBLE_EQ(account2.getBalance(), 125.00);
}