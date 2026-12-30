/** @file CheckingAcount.h */

#ifndef CHECKING_ACCOUNT_H_
#define CHECKING_ACCOUNT_H_

#include "FinancialAccount.h"


class CheckingAccount : public FinancialAccount {
    private:
        double interestRate = 0.0;

    public:
        CheckingAccount(); 
        CheckingAccount(int customerID, std::string customerName, int pinNumber, double interestRate);

        void removeFund(double amount) override;
        double getInterestRate();
        void setInterestRate(double interest);
        bool applyInterest();
};

#include "SavingAccount.cpp"
#endif // CHECKING_ACCOUNT_H