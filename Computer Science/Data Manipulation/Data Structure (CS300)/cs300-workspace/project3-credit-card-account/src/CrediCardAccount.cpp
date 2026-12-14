/** @file CreditCardAccount.cpp */

#include "Transaction.h"
#include "CreditCardAccount.h"
#include <string>

// Constructor
CreditCardAccount::CreditCardAccount(const std::string& name, int accountNumber) {
    accountName = name;
    this->accountNumber = accountNumber;
    headPtr = nullptr;
}

// Destructor
CreditCardAccount::~CreditCardAccount() {
    deleteAllTransactions();
}

// Copy Constructor
CreditCardAccount::CreditCardAccount(const CreditCardAccount& other) {
    accountName = other.accountName;
    accountNumber = other.accountNumber;
    headPtr = nullptr;

    copyTransactions(other);
}

// Assignment operator
CreditCardAccount& CreditCardAccount::operator=(const CreditCardAccount& other) {
    if (this != &other) {
        deleteAllTransactions();

        accountName = other.accountName;
        accountNumber = other.accountNumber;

        copyTransactions(other);
    }

    return *this;
}


void CreditCardAccount::purchase(double amount ) {
    Transaction newTransaction(PURCHASE, amount);
    Node* newNode = new Node{newTransaction, headPtr};
    headPtr = newNode;
}

void CreditCardAccount::credit(double amount) {
    Transaction newTransaction{CREDIT, amount};
    Node* newNode = new Node{newTransaction, headPtr};
    headPtr = newNode;
}

double CreditCardAccount::getBalance() const {
    double balance = 0.0;
    Node* current = headPtr;

    while (current != nullptr) {
        if (current->transaction.getType() == PURCHASE) {
            balance += current->transaction.getAmount();
        } else if (current->transaction.getType() == CREDIT) {
            balance -= current->transaction.getAmount();
        }
        current = current -> next;
    }
    return balance;
}

std::vector<Transaction> CreditCardAccount::getTransactions() const {
    std::vector<Transaction> transactions;
    Node* current = headPtr;

    while (current != nullptr) {
        transactions.push_back(current->transaction);
        current = current->next;
    }
    return transactions;
}






void CreditCardAccount::deleteAllTransactions() {
    Node* current = headPtr;

    while (current != nullptr) {
        Node* nextNode = current->next;

        delete current;

        current = nextNode;
    }

    headPtr = nullptr;
}

void CreditCardAccount::copyTransactions(const CreditCardAccount& other) {
    Node* original = other.headPtr;

    if (original != nullptr) {
        headPtr = new Node{original->transaction, nullptr};

        Node* copy = headPtr;
        original = original->next;

        while (original != nullptr) {
            copy->next = new Node{original->transaction, nullptr};

            copy = copy->next;
            original = original->next;
        }
    }
}