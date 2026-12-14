#include <gtest/gtest.h>

#include <stdexcept>

#include "OneToNSumCalculator.h"

TEST(OneToNSumCalculatorTest, AllMethodsCalculateSmallSums) {
    EXPECT_EQ(OneToNSumCalculator::sumLinear(1), 1);
    EXPECT_EQ(OneToNSumCalculator::sumLinear(5), 15);
    EXPECT_EQ(OneToNSumCalculator::sumQuadratic(5), 15);
    EXPECT_EQ(OneToNSumCalculator::sumConstant(5), 15);
}

TEST(OneToNSumCalculatorTest, AllMethodsCalculateLargerSum) {
    EXPECT_EQ(OneToNSumCalculator::sumLinear(100), 5050);
    EXPECT_EQ(OneToNSumCalculator::sumQuadratic(100), 5050);
    EXPECT_EQ(OneToNSumCalculator::sumConstant(100), 5050);
}

TEST(OneToNSumCalculatorTest, MethodsRejectNonPositiveN) {
    EXPECT_THROW(OneToNSumCalculator::sumLinear(0), std::invalid_argument);
    EXPECT_THROW(OneToNSumCalculator::sumQuadratic(-1), std::invalid_argument);
    EXPECT_THROW(OneToNSumCalculator::sumConstant(0), std::invalid_argument);
}
