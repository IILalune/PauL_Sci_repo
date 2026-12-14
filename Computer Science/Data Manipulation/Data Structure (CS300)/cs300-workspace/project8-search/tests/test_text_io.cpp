#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "text_io.h"

TEST(TextIOTest, TokenizeSplitsOnSpacesAndPunctuationAndLowercases) {
  EXPECT_EQ(tokenize("Hash-Table, big O!"),
            (std::vector<std::string>{"hash", "table", "big", "o"}));
}

TEST(TextIOTest, TokenizeKeepsDigitsAndRepeats) {
  EXPECT_EQ(tokenize("O(n) or O(1)\nO(n)"),
            (std::vector<std::string>{"o", "n", "or", "o", "1", "o", "n"}));
}

TEST(TextIOTest, TokenizeOfTextWithoutWordsIsEmpty) {
  EXPECT_TRUE(tokenize("").empty());
  EXPECT_TRUE(tokenize(" ,.;! ").empty());
}

TEST(TextIOTest, ReadFileOfMissingFileThrows) {
  EXPECT_THROW(readFile("no/such/file.txt"), std::runtime_error);
}

TEST(TextIOTest, ListTextFilesFindsTheCardsInOrder) {
  std::vector<std::string> paths = listTextFiles(std::string(DATA_DIR) + "/cards");
  ASSERT_EQ(paths.size(), 20u);
  EXPECT_EQ(getFileName(paths.front()), "01_abstract_data_types.txt");
  EXPECT_EQ(getFileName(paths.back()), "20_smart_pointers_and_memory.txt");
}

TEST(TextIOTest, ListTextFilesOfMissingDirectoryThrows) {
  EXPECT_THROW(listTextFiles("no/such/directory"), std::runtime_error);
}
