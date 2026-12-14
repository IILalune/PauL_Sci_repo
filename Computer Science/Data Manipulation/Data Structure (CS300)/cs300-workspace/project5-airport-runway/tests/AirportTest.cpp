/** @file AirportTest.cpp */

#include <gtest/gtest.h>
#include <stdexcept>

#include "Airport.h"

TEST(AirportTest, LandingHasPriorityOverEarlierTakeoff) {
    Airport airport;
    airport.requestTakeoff("AA10");
    airport.requestLanding("UA7");

    RunwayAction action = airport.processNext();

    EXPECT_EQ(action.use, RunwayUse::LANDING);
    EXPECT_EQ(action.flightId, "UA7");
}

TEST(AirportTest, FlightsInTheSameQueueUseFirstInFirstOutOrder) {
    Airport airport;
    airport.requestLanding("UA7");
    airport.requestLanding("AS3");

    EXPECT_EQ(airport.processNext().flightId, "UA7");
    EXPECT_EQ(airport.processNext().flightId, "AS3");
}

TEST(AirportTest, TakeoffsProceedWhenNoLandingFlightsWait) {
    Airport airport;
    airport.requestTakeoff("AA10");
    airport.requestTakeoff("DL22");

    RunwayAction action = airport.processNext();

    EXPECT_EQ(action.use, RunwayUse::TAKEOFF);
    EXPECT_EQ(action.flightId, "AA10");
}

TEST(AirportTest, NewLandingHasPriorityOverWaitingTakeoffs) {
    Airport airport;
    airport.requestTakeoff("AA10");
    airport.requestTakeoff("DL22");
    airport.requestLanding("B6");

    RunwayAction action = airport.processNext();

    EXPECT_EQ(action.use, RunwayUse::LANDING);
    EXPECT_EQ(action.flightId, "B6");
    EXPECT_EQ(airport.getNumWaitingToTakeOff(), 2);
}

TEST(AirportTest, CountsAndIdleStateAreCorrect) {
    Airport airport;

    EXPECT_TRUE(airport.isIdle());
    EXPECT_EQ(airport.getNumWaitingToLand(), 0);
    EXPECT_EQ(airport.getNumWaitingToTakeOff(), 0);

    airport.requestLanding("UA7");
    airport.requestTakeoff("AA10");

    EXPECT_FALSE(airport.isIdle());
    EXPECT_EQ(airport.getNumWaitingToLand(), 1);
    EXPECT_EQ(airport.getNumWaitingToTakeOff(), 1);

    airport.processNext();
    EXPECT_EQ(airport.getNumWaitingToLand(), 0);
    EXPECT_EQ(airport.getNumWaitingToTakeOff(), 1);

    airport.processNext();
    EXPECT_TRUE(airport.isIdle());
}

TEST(AirportTest, ProcessNextOnIdleAirportThrows) {
    Airport airport;

    EXPECT_THROW(airport.processNext(), std::out_of_range);
}
