#include "FrequencyCounter.h"

#include <algorithm>

std::vector<SymbolCount> countFrequencies(const std::string& text) {
  int counts[256] = {0};
  for (char c : text) {
    counts[static_cast<unsigned char>(c)]++;
  }
  std::vector<SymbolCount> result;
  for (int value = 0; value < 256; value++) {
    if (counts[value] > 0) {
      SymbolCount sc = {static_cast<char>(value), counts[value]};
      result.push_back(sc);
    }
  }
  // stable_sort keeps the increasing character order for equal counts.
  std::stable_sort(result.begin(), result.end(),
                   [](const SymbolCount& a, const SymbolCount& b) {
                     return a.count < b.count;
                   });
  return result;
}
