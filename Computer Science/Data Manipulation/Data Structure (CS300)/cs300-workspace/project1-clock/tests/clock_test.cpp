/** clock_test.cpp */

#include "Clock.h"
#include <stdexcept>
#include <gtest/gtest.h> 

TEST(Clock_Test, DefaultConstructor) {
    Clock clock_default;
    EXPECT_EQ(clock_default.getHour(), 0);
    EXPECT_EQ(clock_default.getMin(), 0);
}

TEST(Clock_Test, ParamConstructor) {
    Clock clock_norm(12, 34);


    EXPECT_EQ(clock_norm.getHour(), 12);
    EXPECT_EQ(clock_norm.getMin(), 34);

    EXPECT_THROW(Clock(25, 79), std::invalid_argument);
}

TEST(Clock_Test, TestIncrement) {
    Clock increment_norm(12, 34);
    Clock increment_edge(23, 45);

    increment_norm.increment(56);
    EXPECT_EQ(increment_norm.getHour(), 13);
    EXPECT_EQ(increment_norm.getMin(), 30);

    increment_edge.increment(30);
    EXPECT_EQ(increment_edge.getHour(), 0);
    EXPECT_EQ(increment_edge.getMin(), 15);
}

TEST(Clock_Test, NegativeIncrement) {
    Clock clock(12, 30);

    EXPECT_THROW(clock.increment(-10), std::invalid_argument);
}