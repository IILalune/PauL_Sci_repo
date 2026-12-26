#include <iostream>
#include <string>
#include "BoxInterface.h"
#include "MagicBox.h"
#include "PlainBox.h"
#include "ToyBox.h"

int main() {
    MagicBox<int> magicBox;
    ToyBox<int> toyBox;
    PlainBox<int> plainBox;

    enum BoxType {NONE, MAGIC, TOY, PLAIN, EXIT};
    BoxType current = NONE;

    while (true) {
        if (current == NONE) {
            std::cout << "\nSelect a box type:\n";
            std::cout << "1) MagicBox\n";
            std::cout << "2) ToyBox\n";
            std::cout << "3) PlainBox\n";
            std::cout << "4) Exit program\n";
            std::cout << "Enter choice (1-4): ";
            int choice; std::cin >> choice;
            switch (choice) {
                case 1: current = MAGIC; break;
                case 2: current = TOY; break;
                case 3: current = PLAIN; break;
                case 4: std::cout << "Exiting...\n"; return 0;
                default: std::cout << "Invalid choice. Try again.\n"; break;
            }
            continue;
        }

        std::cout << "\nChoose operation on the selected box:\n";
        std::cout << "1) Add item\n";
        std::cout << "2) Check item\n";
        std::cout << "3) Change box type\n";
        std::cout << "4) Exit program\n";
        std::cout << "Enter choice (1-4): ";
        int op; std::cin >> op;
        switch (op) {
            case 1: {
                if (current == TOY) {
                    std::cout << "Select color for ToyBox:\n";
                    std::cout << "0) BLACK 1) RED 2) BLUE 3) GREEN 4) YELLOW 5) WHITE\n";
                    int colInt; std::cin >> colInt;
                    toyBox.setColor(static_cast<Color>(colInt));
                }
                std::cout << "Enter integer to store: ";
                int val; std::cin >> val;
                if (current == MAGIC) magicBox.setItem(val);
                else if (current == TOY) toyBox.setItem(val);
                else if (current == PLAIN) plainBox.setItem(val);
                std::cout << "Item added.\n";
                break;
            }
            case 2: {
                std::cout << "Stored item: ";
                if (current == MAGIC) std::cout << magicBox.getItem();
                else if (current == TOY) std::cout << toyBox.getItem();
                else if (current == PLAIN) std::cout << plainBox.getItem();
                std::cout << "\n";
                break;
            }
            case 3: {
                current = NONE;
                std::cout << "Box changed.\n";
                break;
            }
            case 4: {
                std::cout << "Exiting...\n";
                return 0;
            }
            default:
                std::cout << "Invalid operation. Try again.\n";
        }
    }
    return 0;
}
