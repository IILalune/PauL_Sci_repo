/**
 * @file main.cpp
 * @brief Command-line search engine: indexes the text files of a directory and
 *        answers queries.
 *
 * Usage: project8_app [file-or-directory [query ...]]
 *
 * With no arguments, the app opens the study desk menu. A file or directory
 * supplied on the command line is indexed before the program answers queries.
 */
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "search_engine.h"
#include "text_io.h"

/**
 * @brief Prints the study card desk heading and two lines of index statistics.
 *
 * The first line has the number of documents and the number of distinct words
 * in the index. The second has the number of buckets, the load factor with two
 * digits after the decimal point, and the longest chain of the hash table
 * (engine.getIndex() gives you the table). For example:
 *
 *   < | > Academy Study Card Desk
 *   Indexed 20 study cards with 573 distinct words.
 *   Hash table: 797 buckets, load factor 0.72, longest chain 4.
 *
 * @param[in] engine The search engine, with its documents already added.
 */
void printStatistics(const SearchEngine& engine) {
  // ADD YOUR CODE HERE
  const HashedMap<PostingList, std::string>& index = engine.getIndex();
  std::cout << "< | > Academy Study Card Desk\n";
  std::cout << "Indexed " << engine.getNumberOfDocuments()
            << " study cards with " << engine.getNumberOfWords()
            << " distinct words.\n";
  std::cout << "Hash table: " << index.getTableSize()
            << " buckets, load factor " << std::fixed << std::setprecision(2)
            << index.getLoadFactor() << ", longest chain "
            << index.getLongestChain() << ".\n";
}

/**
 * @brief Searches for a query and prints the result.
 *
 * Print the query between quotation marks, then the number of matching
 * documents ("1 matching card" for exactly one, otherwise "N matching cards"), then each
 * matching document name on its own line, indented by two spaces. For example:
 *
 *   < | > Query "hash table": 4 matching cards
 *     15_map.txt
 *     16_hash_functions.txt
 *     17_collisions.txt
 *     18_load_factor_and_rehashing.txt
 *
 * A query with no words makes search() throw std::invalid_argument. Catch it
 * here and print a line like this one instead (with the query as given):
 *
 *   < | > Query "": Try a topic from class.
 *
 * @param[in] engine The search engine.
 * @param[in] query The words to search for.
 */
void runQuery(const SearchEngine& engine, const std::string& query) {
  // ADD YOUR CODE HERE
  try {
    std::vector<std::string> matches = engine.search(query);
    std::cout << "< | > Query \"" << query << "\": " << matches.size();
    if (matches.size() == 1) {
      std::cout << " matching card\n";
    } else {
      std::cout << " matching cards\n";
    }

    for (const std::string& name : matches) {
      std::cout << "  " << name << "\n";
    }
  } catch (const std::invalid_argument&) {
    std::cout << "< | > Query \"" << query
              << "\": Try a topic from class.\n";
  }
}

/** Loads a single study card or the text cards in a folder. */
void loadCards(SearchEngine& engine, const std::string& path) {
  std::vector<std::string> cardPaths;
  if (std::filesystem::is_directory(path)) {
    cardPaths = listTextFiles(path);
    if (cardPaths.empty()) {
      throw std::runtime_error("The folder has no .txt study cards.");
    }
  } else {
    if (!std::filesystem::is_regular_file(path) ||
        std::filesystem::path(path).extension() != ".txt") {
      throw std::runtime_error("Enter a .txt file or a folder of study cards.");
    }
    cardPaths.push_back(path);
  }

  for (const std::string& cardPath : cardPaths) {
    std::string name = getFileName(cardPath);
    std::string text = readFile(cardPath);
    engine.addDocument(name, text);
  }
}

/** Runs the study desk menu until the user quits or input ends. */
void runStudyDesk(SearchEngine& engine) {
  std::cout << "< | > Welcome to the Academy Study Card Desk.\n";
  std::string choice;

  while (true) {
    std::cout << "\n1. Add study cards\n";
    std::cout << "2. Search study cards\n";
    std::cout << "3. Show index statistics\n";
    std::cout << "4. Quit\n";
    std::cout << "Choose an option:\n";

    if (!std::getline(std::cin, choice)) {
      return;
    }

    if (choice == "1") {
      std::cout << "Enter a .txt file or folder path:\n";
      std::string path;
      if (!std::getline(std::cin, path)) {
        return;
      }

      int previousCount = engine.getNumberOfDocuments();
      try {
        loadCards(engine, path);
        int addedCount = engine.getNumberOfDocuments() - previousCount;
        std::cout << "< | > Study cards added: " << addedCount << "\n";
      } catch (const std::exception& e) {
        std::cout << "< | > Could not load the study cards. " << e.what()
                  << "\n";
      }
    } else if (choice == "2") {
      if (engine.getNumberOfDocuments() == 0) {
        std::cout << "< | > Add a study card before searching.\n";
        continue;
      }

      std::cout << "What are we studying today?\n";
      std::string query;
      if (!std::getline(std::cin, query)) {
        return;
      }
      runQuery(engine, query);
    } else if (choice == "3") {
      printStatistics(engine);
    } else if (choice == "4" || choice == "Quit" || choice == "quit") {
      std::cout << "< | > Study desk closed.\n";
      return;
    } else {
      std::cout << "< | > Choose an option from 1 to 4.\n";
    }
  }
}

int main(int argc, char* argv[]) {
  SearchEngine engine;
  if (argc == 1) {
    runStudyDesk(engine);
    return 0;
  }

  try {
    loadCards(engine, argv[1]);
  } catch (const std::exception& e) {
    std::cerr << "< | > Could not load the study cards. " << e.what() << "\n";
    return 1;
  }

  printStatistics(engine);
  if (argc > 2) {
    for (int i = 2; i < argc; i++) {
      runQuery(engine, argv[i]);
    }
  } else {
    std::cout << "< | > What are we studying today? Type one query per line.\n";
    std::string line;
    while (std::getline(std::cin, line)) {
      runQuery(engine, line);
    }
  }
  return 0;
}
