/** @file CreditCardAccount_main.cpp */

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "CreditCardAccount.h"

int main() {
    // Intro
    std::cout << "Welcome to the <|> Intergalactic Shoppe Account Managment!\n";
    char runAgain = 'y';

    while (runAgain == 'y' || runAgain == 'Y') {
        // Create account
        std::string accountName;
        int accountNumber;

        std::cout << "\nPlease enter the account holder name: ";
        std::getline(std::cin, accountName);

        while (accountName.empty()) {
            std::cout << "Please enter an account holder name: ";
            std::getline(std::cin, accountName);
        }

        std::cout << "Please enter the account number: ";
        while (!(std::cin >> accountNumber) || accountNumber < 0 ||
               std::cin.peek() != '\n') {
            std::cout << "Please enter a valid account number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        CreditCardAccount account(accountName, accountNumber);
        char confirm = 'y';
        std::string answer;

        // Ask for transaction information.
        while (confirm == 'y' || confirm == 'Y') {
            char transactionType;
            double amount;

            std::cout << "\nWould you like to make a PURCHASE or CREDIT? (p/c): ";
            std::getline(std::cin, answer);

            while (answer != "p" && answer != "P" && answer != "c" &&
                   answer != "C") {
                std::cout << "Please enter p for purchase or c for credit: ";
                std::getline(std::cin, answer);
            }

            transactionType = answer[0];

            std::cout << "Please enter the transaction amount: ";
            while (!(std::cin >> amount) || amount < 0 || std::cin.peek() != '\n') {
                std::cout << "Please enter a valid transaction amount: ";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (transactionType == 'p' || transactionType == 'P') {
                account.purchase(amount);
            }
            else {
                account.credit(amount);
            }

            std::cout << "Would you like to add another transaction? "
                      << "(y/n, Enter = n): ";
            std::getline(std::cin, answer);

            if (answer.empty()) {
                confirm = 'n';
            }

            while (!answer.empty() && answer != "y" && answer != "Y" &&
                   answer != "n" && answer != "N") {
                std::cout << "Please enter y or n: ";
                std::getline(std::cin, answer);
            }

            if (!answer.empty()) {
                confirm = answer[0];
            }
        }

        // Display the account summary.
        std::vector<Transaction> transactions = account.getTransactions();
        int transactionCount = transactions.size();
        double purchaseTotal = 0.0;
        double creditTotal = 0.0;
        int purchaseCount = 0;
        int creditCount = 0;

        for (int i = 0; i < transactionCount; i++) {
            if (transactions[i].getType() == PURCHASE) {
                purchaseTotal += transactions[i].getAmount();
                purchaseCount++;
            }
            else if (transactions[i].getType() == CREDIT) {
                creditTotal += transactions[i].getAmount();
                creditCount++;
            }
        }

        std::cout << "\nNumber of transactions: " << transactionCount << "\n";
        std::cout << "Number of purchases: " << purchaseCount << "\n";
         std::cout << "Number of credits: " << creditCount << "\n";
        std::cout << "Total purchase amount: <|>" << std::fixed
                  << std::setprecision(2) << purchaseTotal << "\n";
        std::cout << "Total credit amount: >|<" << std::fixed
                  << std::setprecision(2) << creditTotal << "\n";
        std::cout << "Current account balance: <> " << std::fixed
                  << std::setprecision(2) << account.getBalance() << "\n";

        std::cout << "Would you like to view the transaction list? (y/n, Enter = n): ";
        std::getline(std::cin, answer);

        if (answer == "y" || answer == "Y") {
            std::cout << "\nTransaction list:\n";

            for (int i = 0; i < transactionCount; i++) {
                std::string type = "Credit : >|< ";

                if (transactions[i].getType() == PURCHASE) {
                    type = "Purchase : <|> ";
                }

                std::cout << i + 1 << ". " << type << std::fixed
                          << std::setprecision(2) << transactions[i].getAmount() << "\n";
            }
        }

        std::cout << "Would you like to run the program again? (y/n, Enter = n): ";
        std::getline(std::cin, answer);

        if (answer.empty()) {
            runAgain = 'n';
        }

        while (!answer.empty() && answer != "y" && answer != "Y" &&
               answer != "n" && answer != "N") {
            std::cout << "Please enter y or n: ";
            std::getline(std::cin, answer);
        }

        if (!answer.empty()) {
            runAgain = answer[0];
        }
    }

    std::cout << "Thank you for your patronage with <|>!\n";

    return 0;
}
