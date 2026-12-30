/** @file CheckingAccount.h */

#ifndef CHECKING_ACCOUNT_H_
#define CHECKING_ACCOUNT_H

#include "FinancialAccount.h"

class CheckingAccount : public FinancialAccount {
    private:
        double overdraftFee;
        
    public:
        void removeFund(double amount) override;  
};

#endif // CHECKING_ACOCUNT_H