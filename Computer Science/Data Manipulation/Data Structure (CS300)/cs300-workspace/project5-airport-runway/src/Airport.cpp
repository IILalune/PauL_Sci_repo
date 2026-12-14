/** @file Airport.cpp */

#include "Airport.h"
#include <stdexcept>

void Airport::requestLanding(const std::string& flightId) {
    landingQueue.enqueue(flightId);
}

void Airport::requestTakeoff(const std::string& flightId) {
    takeoffQueue.enqueue(flightId);
}

RunwayAction Airport::processNext() {
    
    if (!landingQueue.isEmpty()) {
        RunwayAction action;
        action.use = RunwayUse::LANDING;
        action.flightId = landingQueue.peek();
        landingQueue.dequeue();
        return action;
    }

    if (!takeoffQueue.isEmpty()) {
        RunwayAction action;
        action.use = RunwayUse::TAKEOFF;
        action.flightId = takeoffQueue.peek();
        takeoffQueue.dequeue();
        return action;
    }

    throw std::out_of_range("Airport::processNext(): the airport is idle");
}

bool Airport::isIdle() const {
    return landingQueue.isEmpty() && takeoffQueue.isEmpty();
}

int Airport::getNumWaitingToLand() const {
    return landingQueue.getCurrentSize();
}

int Airport::getNumWaitingToTakeOff() const {
    return takeoffQueue.getCurrentSize();
}
