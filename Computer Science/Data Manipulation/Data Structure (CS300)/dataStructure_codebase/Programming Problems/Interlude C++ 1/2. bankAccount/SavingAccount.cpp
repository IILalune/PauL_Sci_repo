/** @file CheckingAccount.cpp */

#include "SavingAccount.h"

CheckingAccount::CheckingAccount () 
    :   FinancialAccount(),
        interestRate(0.0) {
}

CheckingAccount::CheckingAccount(int customerID, std::string customerName, int pinNumber, double interestRate) 
    :   FinancialAccount(customerID, customerName, pinNumber),
        interestRate(interestRate) {
}

void CheckingAccount::removeFund(double amount) {
    double fund = checkFund();
    if (amount > 0.0 && amount <= fund) {
        FinancialAccount::removeFund(amount);
    }
}

double CheckingAccount::getInterestRate() {
    return interestRate;
}

void CheckingAccount::setInterestRate(double interest) {
    interestRate = interest;
}

bool CheckingAccount::applyInterest() {
    double accountFund = checkFund();
    if (accountFund <= 0.0) {return false;}
    double interestFund = accountFund * getInterestRate();
    addFund(interestFund);
    return true;
}


