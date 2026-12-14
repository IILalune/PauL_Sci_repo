/**
 * @file prime_util.h
 * @brief Finding a prime number for the size of a hash table.
 */
#ifndef PRIME_UTIL_H_
#define PRIME_UTIL_H_

/**
 * Finds the smallest prime number that is at least n.
 *
 * @param[in] n a number
 * @return the smallest prime p with p >= n (2 if n < 2)
 */
int nextPrime(int n);

#endif  // PRIME_UTIL_H_
