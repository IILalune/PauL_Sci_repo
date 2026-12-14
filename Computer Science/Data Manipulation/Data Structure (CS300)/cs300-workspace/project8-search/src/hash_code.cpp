/**
 * @file hash_code.cpp
 * @brief Implementation of hashCode().
 */
#include "hash_code.h"

std::size_t hashCode(const std::string& key) {
  std::size_t hash = 0;
  for (char c : key) {
    hash = 31 * hash + c;
  }
  return hash;
}
