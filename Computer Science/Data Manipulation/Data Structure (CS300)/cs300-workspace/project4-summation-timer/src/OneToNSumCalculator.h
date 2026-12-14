/** @file OneToNSumCalculator.h*/

#ifndef ONE_TO_NSUM_CALCULATOR_H
#define ONE_TO_NSUM_CALCULATOR_H

#include <stdexcept>

class OneToNSumCalculator {
    public:
    /**
     * @brief Return the sum from 1 to n with 1 loop for linear operation
     * @pre Must be positive and non-zero
     * @post Return the sum of all integer from 1 through n
     * @param n  The number to calculated to
     * @return The sum from 1 to n. 
     */
    static long long sumLinear(int n); 
    
     /**
     * @brief Return the sum from 1 to n with a nested loop for quadratic operation
     * @pre Must be positive and non-zero
     * @post Return the sum of all integer from 1 through n
     * @param n  The number to calculated to
     * @return The sum from 1 to n. 
     */
    static long long sumQuadratic(int n);

     /**
     * @brief Return the sum from 1 to n with an instant using a mathematical formular
     * @pre Must be positive and non-zero
     * @post Return the sum of all integer from 1 through n
     * @param n  The number to calculated to
     * @return The sum from 1 to n. 
     */
    static long long sumConstant(int n); 
};

#endif 