#include <iostream>
#include <stdexcept>
#include "Clock.h"

int main() {
    int hour = 0;
    int minute = 0;

    std::cout << "<|>.... \n";
    while (true) {
            std::cout << "Please enter the current time...! \n"  ;
            std::cout << "Current hour: " ;
            std::cin >> hour;
            std::cout << "Current minute: " ;
            std::cin >> minute; 
        try {
            Clock testClock(hour, minute);
            break;
        }
        catch (const std::invalid_argument& e) {
            std::cout << e.what() << "\n";
        }
    }

    Clock clock(hour, minute);
    std::cout << "Current time location registered <|>....!\n";

    int increment = 0;
    
    while (true) {
        std::cout << "...........\n";
        std::cout << "Please enter amount of time to increment, in precise minute!  \n Increment Time (minutes): ";
        std::cin >> increment;

        try {
            clock.increment(increment);
            break;
        }
        catch (const std::invalid_argument& e) {
            std::cout << e.what() << "\n";
        }
    }
    
    std::cout << "<|>...... \n";
    std::cout << "<|>!!! \n";
    std::cout << "Welcome to the future! \n" << "The time is "; 
    clock.getTime();
    std::cout << "\n";
    std::cout << "Thank you for choosing <|> TimeExpress! Stay safe! \n";

    return 0;
}