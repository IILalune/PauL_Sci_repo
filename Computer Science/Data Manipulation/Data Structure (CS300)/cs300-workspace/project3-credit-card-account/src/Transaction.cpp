/** @file Transaction.cpp */

#include "Transaction.h"

Transaction::Transaction(TransactionType type, double amount) {
    transactionType = type;
    this->amount = amount; 
}

TransactionType Transaction::getType() const {
    return transactionType;
}

double Transaction::getAmount() const {
    return amount;
}