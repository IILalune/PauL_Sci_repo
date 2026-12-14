/** @file main.cpp */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "ArrayShoppingCart.h"

int main() {
    // Intro
    std::cout << "Welcome to the < | > Intergalatic shopping cart!\n";

    // Create cart
    ArrayShoppingCart cart;
    char confirm = 'y';
    std::string answer;
    int emptyCartCount = 0;

    // Ask for name, price and quantity
    while (true) {
        confirm = 'y';

        while (confirm == 'y' || confirm == 'Y') {
            Product product;
            int quantity;

            std::cout << "\nPlease enter the product name: ";
            std::getline(std::cin, product.name);

            if (!product.name.empty()) {
                std::cout << "Please enter the product price: ";
                while (!(std::cin >> product.price) || product.price < 0 || std::cin.peek() != '\n') {
                    std::cout << "\nPlease enter a valid price: ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                std::cout << "Please enter the quantity you wish to purchase: ";
                while (!(std::cin >> quantity) || quantity < 0 || std::cin.peek() != '\n') {
                    std::cout << "\nPlease enter a whole number for quantity: ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                for (int i = 0; i < quantity; i++) {
                    cart.add(product);
                }
            }
            else {
                std::cout << "No product was added.\n";
            }

            std::cout << "Would you like to add another product? (y/n, Enter = n): ";
            std::getline(std::cin, answer);

            if (answer.empty()) {
                confirm = 'n';
            }

            while (!answer.empty() && answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
                std::cout << "Please enter y or n: ";
                std::getline(std::cin, answer);
            }

            if (!answer.empty()) {
                confirm = answer[0];
            }
        }

        if (cart.getCurrentSize() != 0) {
            break;
        }

        emptyCartCount++;
        std::cout << "\nYour cart is empty < >.\n";

        if (emptyCartCount == 2) {
            std::cout << "Your cart is still empty < > !`.\n";
            break;
        }

        std::cout << "Would you like to try again? (y/n, Enter = n): ";
        std::getline(std::cin, answer);

        if (answer.empty()) {
            confirm = 'n';
        }

        while (!answer.empty() && answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
            std::cout << "Please enter y or n: ";
            std::getline(std::cin, answer);
        }

        if (!answer.empty()) {
            confirm = answer[0];
        }

        if (confirm != 'y' && confirm != 'Y') {
            break;
        }
    }

    // If done adding, calculate total cost
    if (cart.getCurrentSize() != 0) {
        std::cout << "\nNumber of products: " << cart.getCurrentSize() << "\n";
        std::cout << "The total cost is: <|> " << std::fixed
                  << std::setprecision(2) << cart.totalCost() << "\n";
    }

    // goodbye
    std::cout << "Thank you for your patronage with <|>! \n";

    return 0;
}
