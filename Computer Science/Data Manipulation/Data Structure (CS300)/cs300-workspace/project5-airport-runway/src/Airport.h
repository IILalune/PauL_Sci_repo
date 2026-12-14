/** @file Airport.h */

#ifndef AIRPORT_H_
#define AIRPORT_H_

#include <string>
#include "ArrayQueue.h"

/** @brief The two possible ways an airplane can use the runway. */
enum class RunwayUse { LANDING, TAKEOFF };

/** @brief Describes one completed use of the runway. */
struct RunwayAction {
    RunwayUse use;
    std::string flightId;
};

/**
 * @brief Manages landing and takeoff requests for an airport with one runway.
 *              Landing requests always have priority over takeoff requests.
 */
class Airport {
public:
    /** @brief Add a flight to the landing queue. */
    void requestLanding(const std::string& flightId);

    /** @brief Add a flight to the takeoff queue. */
    void requestTakeoff(const std::string& flightId);

    /**
     * @brief Process the next airplane waiting to use the runway.
     * @return The landing or takeoff action that occurred.
     * @throw std::out_of_range If no airplane is waiting.
     */
    RunwayAction processNext();

    /** @brief Check whether no airplanes are waiting. */
    bool isIdle() const;

    /** @brief Get the number of airplanes waiting to land. */
    int getNumWaitingToLand() const;

    /** @brief Get the number of airplanes waiting to take off. */
    int getNumWaitingToTakeOff() const;

private:
    ArrayQueue<std::string> landingQueue;
    ArrayQueue<std::string> takeoffQueue;
};

#endif  // AIRPORT_H_
