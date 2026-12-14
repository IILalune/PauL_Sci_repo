#include "TextIO.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>

std::string readTextFile(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("Cannot open file: " + path);
  }
  std::string raw((std::istreambuf_iterator<char>(in)),
                  std::istreambuf_iterator<char>());
  raw.erase(std::remove(raw.begin(), raw.end(), '\r'), raw.end());
  if (!raw.empty() && raw.back() == '\n') {
    raw.pop_back();
  }
  return raw;
}

std::string describeSymbol(char symbol) {
  unsigned char value = static_cast<unsigned char>(symbol);
  if (symbol == '\n') {
    return "'\\n'";
  }
  if (symbol == '\t') {
    return "'\\t'";
  }
  if (value >= 32 && value <= 126) {
    return std::string("'") + symbol + "'";
  }
  const char* hex = "0123456789ABCDEF";
  return std::string("'\\x") + hex[value / 16] + hex[value % 16] + "'";
}

void printFrequencies(const std::vector<SymbolCount>& counts, std::ostream& out) {
  for (const SymbolCount& sc : counts) {
    out << "  " << describeSymbol(sc.symbol) << " " << sc.count << "\n";
  }
}

void printCodeTable(const std::map<char, std::string>& codeTable,
                    std::ostream& out) {
  std::vector<char> symbols;
  for (const auto& entry : codeTable) {
    symbols.push_back(entry.first);
  }
  std::sort(symbols.begin(), symbols.end(), [](char a, char b) {
    return static_cast<unsigned char>(a) < static_cast<unsigned char>(b);
  });
  for (char symbol : symbols) {
    out << "  " << describeSymbol(symbol) << " " << codeTable.at(symbol) << "\n";
  }
}
