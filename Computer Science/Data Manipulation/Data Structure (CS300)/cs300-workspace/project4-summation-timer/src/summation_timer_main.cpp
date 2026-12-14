/**
 * Institution: Bellevue College
 * Course: Data Structure 
 * Quarter: Fall 2026
 * Student name: Paul Hoang
 * Program description: Calculate the Sum from 1 to input n 
 * @file summation_timer_main
 */

#include <chrono>
#include <fstream>
#include <iostream>
#include <string>

#include "OneToNSumCalculator.h"

const int NUMBER_OF_TRIALS = 5;

long long getMedian(long long times[]);

int main() {
    int maxN;
    int increment;
    std::string fileName;

    std::cout << "<Welcome <|>! \n";
    std::cout << "<|> One-to-N Time Dialtion Summation Timer Analyzer For HyperDrive <|>\n";
    std::cout << "Enter the maximum n: ";
    std::cin >> maxN;

    std::cout << "Enter the increment: ";
    std::cin >> increment;

    std::cout << "Enter the CSV file name: ";
    std::cin >> fileName;

    if (fileName.length() < 4 ||
        fileName.substr(fileName.length() - 4) != ".csv") {
        fileName += ".csv";
    }

    std::ofstream outputFile(fileName);
    if (!outputFile) {
        std::cout << "Could not open the CSV file.\n";
        return 1;
    }

    outputFile << "n,linear time (ns),quadratic time (ns),constant time (ns)\n";

    for (int n = 1; n <= maxN; n += increment) {
        long long linearTimes[NUMBER_OF_TRIALS];
        long long quadraticTimes[NUMBER_OF_TRIALS];
        long long constantTimes[NUMBER_OF_TRIALS];

        for (int trial = 0; trial < NUMBER_OF_TRIALS; trial++) {
            auto start = std::chrono::steady_clock::now();
            long long linearAnswer = OneToNSumCalculator::sumLinear(n);
            auto end = std::chrono::steady_clock::now();
            linearTimes[trial] = std::chrono::duration_cast<std::chrono::nanoseconds>(
                end - start).count();

            start = std::chrono::steady_clock::now();
            long long quadraticAnswer = OneToNSumCalculator::sumQuadratic(n);
            end = std::chrono::steady_clock::now();
            quadraticTimes[trial] = std::chrono::duration_cast<std::chrono::nanoseconds>(
                end - start).count();

            start = std::chrono::steady_clock::now();
            long long constantAnswer = OneToNSumCalculator::sumConstant(n);
            end = std::chrono::steady_clock::now();
            constantTimes[trial] = std::chrono::duration_cast<std::chrono::nanoseconds>(
                end - start).count();
        }

        outputFile << n << "," << getMedian(linearTimes) << ","
                   << getMedian(quadraticTimes) << ","
                   << getMedian(constantTimes) << "\n";
    }

    std::cout << "CSV file created: " << fileName << "\n";
    return 0;
}

/** Sorts the five times and returns the middle time. */
long long getMedian(long long times[]) {
    for (int i = 0; i < NUMBER_OF_TRIALS - 1; i++) {
        for (int j = 0; j < NUMBER_OF_TRIALS - i - 1; j++) {
            if (times[j] > times[j + 1]) {
                long long temporary = times[j];
                times[j] = times[j + 1];
                times[j + 1] = temporary;
            }
        }
    }

    return times[NUMBER_OF_TRIALS / 2];
}
