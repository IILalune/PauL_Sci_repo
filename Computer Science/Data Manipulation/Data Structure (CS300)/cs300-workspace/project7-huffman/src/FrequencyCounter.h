/**
 * @file FrequencyCounter.h
 * @brief Counts how often each character occurs in a text. Provided: do not change.
 */
#ifndef FREQUENCY_COUNTER_H_
#define FREQUENCY_COUNTER_H_

#include <string>
#include <vector>

/** A character and the number of times it occurs in a text. */
struct SymbolCount {
  char symbol;
  int count;
};

/**
 * @brief Counts the characters of a text.
 * @param[in] text Any text, including an empty one.
 * @return one SymbolCount for each distinct character, in order of increasing
 *         count; characters with equal counts are in increasing order of their
 *         value as an unsigned char. The result is empty for an empty text.
 */
std::vector<SymbolCount> countFrequencies(const std::string& text);

#endif  // FREQUENCY_COUNTER_H_
