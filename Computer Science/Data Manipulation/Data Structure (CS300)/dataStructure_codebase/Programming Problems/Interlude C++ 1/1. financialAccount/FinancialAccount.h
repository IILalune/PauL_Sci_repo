/** @file FinancialAccount.h */
#ifndef FINANCIAL_ACCOUNT_H_
#define FINANCIAL_ACCOUNT_H_

#include <string>
#include "Transaction.h"

class FinancialAccount : public Transaction {
    private: 
        int customerID;
        std::string customerName;
        double accountFund;
        int pinNumber;

        int getPin() const; 

    public:
        FinancialAccount();
        FinancialAccount(int customerID, std::string customerName, int pinNumber);

        void addFund(int amount) override;
        void removeFund(double amount) override;
        double checkFund() const override;
        bool checkPin(int pin) const override; 
};

#include "FinancialAccount.cpp"

#endif  // FINACIAL_ACCOUNT_H