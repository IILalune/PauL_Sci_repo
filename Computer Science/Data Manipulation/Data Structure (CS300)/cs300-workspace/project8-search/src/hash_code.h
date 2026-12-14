/**
 * @file hash_code.h
 * @brief The hash code of a string.
 */
#ifndef HASH_CODE_H_
#define HASH_CODE_H_

#include <cstddef>
#include <string>

/**
 * Computes the hash code of a string: start with 0 and, for
 * each character c in order, set hash = 31 * hash + c. The size_t arithmetic
 * wraps around on overflow, which is what we want.
 *
 * @param[in] key the string to hash
 * @return the hash code (not yet compressed to a table index)
 */
std::size_t hashCode(const std::string& key);

#endif  // HASH_CODE_H_
