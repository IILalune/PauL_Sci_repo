/**
 * @file main.cpp
 * @brief TODO: read messages from a file into a LinkedList, sort them by
 *        subject with mergeSort(), and print them before and after.
 */
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "LinkedList.h"
#include "Message.h"
#include "MessageIO.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <message-file>\n";
    return 1;
  }

  std::ifstream input(argv[1]);
  if (!input.is_open()) {
    std::cerr << "Error: cannot open " << argv[1] << "\n";
    return 1;
  }

  LinkedList<Message> messages;
  std::string line;
  while (std::getline(input, line)){
    if (line.empty()) {
      continue;
    } 
    try {
      messages.insert(messages.getLength() + 1, parseMessage(line));
    } catch (const std::invalid_argument &error) {
      std::cerr << error.what() << "\n";
      return 1;
    }
  }

  std::cout << "Read " << messages.getLength() << " messages.\n";
  std::cout << "Before sorting:\n";
  printMessages(messages, std::cout);

  messages.mergeSort();

  std::cout << "After sorting:\n";
  printMessages(messages, std::cout);
  return 0;
}
