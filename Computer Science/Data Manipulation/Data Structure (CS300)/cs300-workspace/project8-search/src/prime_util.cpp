/**
 * @file prime_util.cpp
 * @brief Implementation of nextPrime(). Provided.
 */
#include "prime_util.h"

namespace {

bool isPrime(int n) {
  if (n < 2) {
    return false;
  }
  for (int divisor = 2; divisor * divisor <= n; divisor++) {
    if (n % divisor == 0) {
      return false;
    }
  }
  return true;
}

}  // namespace

int nextPrime(int n) {
  int candidate = (n < 2) ? 2 : n;
  while (!isPrime(candidate)) {
    candidate++;
  }
  return candidate;
}
