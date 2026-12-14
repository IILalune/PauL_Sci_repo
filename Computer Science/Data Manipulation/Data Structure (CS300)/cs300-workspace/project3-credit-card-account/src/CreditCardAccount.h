/* @file CreditCardAccount.h*/

#ifndef CREDIT_CARD_ACCOUNT_H_
#define CREDIT_CARD_ACCOUNT_H_

#include <vector>
#include "Transaction.h"
#include <string>


struct Node {
    Transaction transaction;
    Node* next;
};

class CreditCardAccount {
    public:

        // Constructor 
        CreditCardAccount ( const std::string& name, int accountNumber);
        
        // Destructor
        ~CreditCardAccount();

        // Copy Constructor
        CreditCardAccount(const CreditCardAccount& other);
        
        // Assignment Operator
        CreditCardAccount& operator=(const CreditCardAccount& other);


        /** 
         * @brief Record a transaction to the credit account using purchase.
         * @param amount The purchase amount.
         */
        void purchase(double amount);
        
        /** 
         * @brief  Record a transaction to the credit acount using credits
         * @param amount The amount of credit.
         */
         void credit(double amount);
        
         /** @brief Get the total balance of all transactions in the account. */
        double getBalance() const;

        /** @brief Create a vector that contain all the transactions. */
        std::vector<Transaction> getTransactions() const;

    private:
        std::string accountName;
        int accountNumber;        
        Node* headPtr;

        void deleteAllTransactions();
        void copyTransactions(const CreditCardAccount& other);
};

#endif