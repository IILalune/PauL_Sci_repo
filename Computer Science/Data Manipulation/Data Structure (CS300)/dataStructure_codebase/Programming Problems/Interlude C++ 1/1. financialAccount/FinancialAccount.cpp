/** @file FinancialAccount.cpp */

#include "FinancialAccount.h"
#include <string>

FinancialAccount::FinancialAccount() 
    :  FinancialAccount(0, "", 0) {
}

FinancialAccount::FinancialAccount(int customerID, std::string customerName, int pinNumber) {
    this->customerID = customerID;
    this->customerName = customerName;
    this->pinNumber = pinNumber;
    this->accountFund = 0.0;
}

int FinancialAccount::getPin()  const { return pinNumber;}

void FinancialAccount::addFund(int amount) {
    accountFund += amount;
}

void FinancialAccount::removeFund(int amount) {
    accountFund -= amount;
}

double FinancialAccount::checkFund() const {
    return accountFund; 
}

bool FinancialAccount::checkPin(int enteredPin) const {
    int pin = getPin();
    if (enteredPin == pin) {return true;}
    return false;
}

