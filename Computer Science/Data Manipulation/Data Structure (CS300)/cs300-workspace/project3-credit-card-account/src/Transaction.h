/** @file Transaction.h*/

#ifndef TRANSACTION_H_
#define TRANSACTION_H_
enum TransactionType {
    PURCHASE, CREDIT
};

class Transaction {
    public:
        /**
         *  @brief Record the transaction type and the amount.  
         *  @param type Transaction type {PURCHASE, CREDIT}
         *  @param amount The amount of the transaction
        */
        Transaction(TransactionType type, double amount);


        /** @return The type of the transcation*/
        TransactionType getType() const;

        /** @return The amount of the transaction */
        double getAmount() const;

    private: 
        TransactionType transactionType;
        double amount;
    };

 #endif 
        