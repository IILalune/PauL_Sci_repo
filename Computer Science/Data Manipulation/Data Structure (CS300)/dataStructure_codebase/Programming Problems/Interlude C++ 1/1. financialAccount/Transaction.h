/** @file Transaction.h */
#ifndef TRANSACTION_H_
#define TRANSACTION_H_


class Transaction {
    virtual void addFund(int amount) = 0;
    virtual void removeFund(double amount) = 0;
    virtual double checkFund() const = 0;
    virtual bool checkPin(int pin) const = 0;
};

#endif // TRANSACTION_H_
