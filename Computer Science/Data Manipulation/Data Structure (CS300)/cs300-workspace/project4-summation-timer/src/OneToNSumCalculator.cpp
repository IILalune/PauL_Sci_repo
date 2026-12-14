/** @file OneToNSumCalculator.cpp */

#include "OneToNSumCalculator.h"
#include <stdexcept>


long long OneToNSumCalculator::sumLinear(int n) {
    if (n <= 0) {
        throw std::invalid_argument("n must be positive");
    }

    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

long long OneToNSumCalculator::sumQuadratic(int n) {
    if (n <= 0) {
        throw std::invalid_argument("n must be positive");
    }
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j == i) {
                sum += i;
            }
        }
    }
    return sum;
}

long long OneToNSumCalculator::sumConstant(int n) {
    if (n <= 0) {
        throw std::invalid_argument("n must be positive");
    }
    long long sum = n;
    return sum * (n + 1) / 2;
}
