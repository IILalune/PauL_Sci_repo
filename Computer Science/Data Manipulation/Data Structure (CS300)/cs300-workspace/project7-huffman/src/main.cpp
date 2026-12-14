/**
 * @file main.cpp
 * @brief Compresses a text file with a Huffman code and reports the result.
 *
 * Usage: project7_app <text-file>
 */
#include <iostream>
#include <iomanip>
#include <string>

#include "HuffmanCoder.h"
#include "TextIO.h"

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <text-file>\n";
    return 1;
  }
  try {
    std::string text = readTextFile(argv[1]);
    HuffmanCoder coder(text);

    std::cout << "Read " << text.size() << " characters, " << coder.getNumberOfLeaves() << " distinct symbols.\n";
    std::cout << "Frequencies (lowest first):\n";
    printFrequencies(coder.getCounts(), std::cout);
    std::cout << "Code table:\n";
    printCodeTable(coder.getCodeTable(), std::cout);

    std::string encoded = coder.encode(text);
    std::string decoded = coder.decode(encoded);
    std::size_t longestCode = 0;

    for (const auto& entry : coder.getCodeTable()) {
      if (entry.second.size() > longestCode) {
        longestCode = entry.second.size();
      }
    }

    std::string displayedBits = encoded;
    if (displayedBits.size() > 64) {
      displayedBits = displayedBits.substr(0, 64) + "...";
    }

    int originalBits = static_cast<int>(text.size()) * 8;
    double percentage = static_cast<double>(encoded.size()) / originalBits * 100.0;

    std::cout << "Tree height: " << coder.getHeight() << "\n";
    std::cout << "Longest code: " << longestCode << " bits\n";
    std::cout << "Encoded (" << encoded.size() << " bits): "
              << displayedBits << "\n";
    std::cout << "Compression: " << encoded.size() << " bits instead of "
              << originalBits << " bits (" << std::fixed << std::setprecision(1)
              << percentage << "% of the original size).\n";
    std::cout << "Decoded text matches the original: "
              << (decoded == text ? "yes" : "no") << "\n";
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
