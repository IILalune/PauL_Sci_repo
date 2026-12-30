/** @file CheckingAccount.cpp */

#include "CheckingAccount.h"

void CheckingAccount::removeFund(double amount) {
    double fund = checkFund();
    fund -= amount;
    if (fund < 0.0) {
        fund -= overdraftFee;
    }
}

