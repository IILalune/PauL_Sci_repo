#include "Clock.h"
#include <iostream>
#include <stdexcept>

// Constructors
Clock::Clock() {
    hour = 0;
    minute = 0;
}

Clock::Clock(int setHour, int setMin) {

    if (setHour < 0 || setHour > 23 || 
           setMin < 0 || setMin > 59) {
        throw std::invalid_argument("Invalid Time location!");
    }
    minute = setMin;
    hour = setHour;
}

// Access Methods
int Clock::getHour() const {
    return hour;
}
int Clock::getMin() const {
    return minute;
}
void Clock::getTime() {
    std::cout << getHour() << " " << getMin(); 
}

void Clock::setTime(int newHour, int newMin) {
    hour = newHour;
    minute = newMin;
}

void Clock::increment(int add_minutes) {

    if (add_minutes <= 0) {
                throw std::invalid_argument("\n Time flow is a constant flow in one direction, it can not stands still nor travels backward! \n Please try foward! \n");
    } 
    
    // Current time in minute
    int incremented_time = (( (hour * 60) + minute) + add_minutes ) % 1440;

    int newHour = incremented_time / 60;
    int newMin = incremented_time % 60;
    
    setTime(newHour, newMin);
}


