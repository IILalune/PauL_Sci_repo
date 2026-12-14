/**
 * @file TextIO.h
 * @brief Helpers for reading a text file and printing frequencies and codes.
 *        Provided: do not change.
 */
#ifndef TEXT_IO_H_
#define TEXT_IO_H_

#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "FrequencyCounter.h"

/**
 * @brief Reads a whole text file.
 *
 * Removes every carriage return ('\r') and one final newline, if the file ends
 * with one, so that the result does not depend on the operating system or on
 * whether an editor added a final newline.
 * @param[in] path The path of the file.
 * @return the text of the file.
 * @throw std::runtime_error if the file cannot be opened.
 */
std::string readTextFile(const std::string& path);

/**
 * @brief Describes a character for printing: 'A', '\n', ' ', or '\x80'.
 * @param[in] symbol The character to describe.
 * @return the description, including the single quotes.
 */
std::string describeSymbol(char symbol);

/**
 * @brief Prints one line per symbol: two spaces, the symbol as describeSymbol()
 *        shows it, a space, and the count. Lines are in the order of the vector.
 */
void printFrequencies(const std::vector<SymbolCount>& counts, std::ostream& out);

/**
 * @brief Prints one line per code: two spaces, the symbol as describeSymbol()
 *        shows it, a space, and the code. Lines are in increasing order of the
 *        symbol's value as an unsigned char.
 */
void printCodeTable(const std::map<char, std::string>& codeTable,
                    std::ostream& out);

#endif  // TEXT_IO_H_
