/** @file main.cpp */

#include <iostream>
#include "Airport.h"

void printRunwayAction(const RunwayAction& action);

int main() {
    // <|> One-runway airport scenario from Homework 5.
    Airport airport;

    airport.requestTakeoff("AA10");
    airport.requestTakeoff("DL22");
    airport.requestLanding("UA7");
    airport.requestTakeoff("WN5");
    airport.requestLanding("AS3");

    printRunwayAction(airport.processNext());

    airport.requestLanding("B6");

    while (!airport.isIdle()) {
        printRunwayAction(airport.processNext());
    }

    return 0;
}

void printRunwayAction(const RunwayAction& action) {
    if (action.use == RunwayUse::LANDING) {
        std::cout << "Flight " << action.flightId << " lands.\n";
    }
    else {
        std::cout << "Flight " << action.flightId << " takes off.\n";
    }
}
