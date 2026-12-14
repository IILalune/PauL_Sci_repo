/**
 * @file test_build_tree.cpp
 * @brief Tests for HuffmanCoder::buildTree() and the code table.
 */
#include <gtest/gtest.h>

#include <map>
#include <stdexcept>
#include <string>

#include "HuffmanCoder.h"

namespace {

using CodeTable = std::map<char, std::string>;

TEST(BuildTreeTest, EmptyCountsThrow) {
  std::vector<SymbolCount> none;
  EXPECT_THROW(HuffmanCoder::buildTree(none), std::invalid_argument);
}

TEST(BuildTreeTest, OneCountIsALeaf) {
  std::vector<SymbolCount> one = {{'z', 4}};
  HuffmanNodePtr root = HuffmanCoder::buildTree(one);
  ASSERT_NE(root, nullptr);
  EXPECT_TRUE(root->isLeaf());
  EXPECT_EQ(root->getItem().symbol, 'z');
  EXPECT_EQ(root->getItem().frequency, 4);
}

TEST(BuildTreeTest, TwoCountsMakeOneInternalNode) {
  std::vector<SymbolCount> two = {{'a', 1}, {'b', 3}};
  HuffmanNodePtr root = HuffmanCoder::buildTree(two);
  ASSERT_NE(root, nullptr);
  EXPECT_FALSE(root->isLeaf());
  EXPECT_EQ(root->getItem().frequency, 4);
  EXPECT_EQ(root->getLeftChildPtr()->getItem().symbol, 'a');
  EXPECT_EQ(root->getRightChildPtr()->getItem().symbol, 'b');
}

// The example from the textbook's figure: C=1, B=3, D=9, A=12, E=15.
TEST(BuildTreeTest, TextbookExampleRootFrequencyAndShape) {
  std::vector<SymbolCount> counts = {{'C', 1}, {'B', 3}, {'D', 9}, {'A', 12}, {'E', 15}};
  HuffmanNodePtr root = HuffmanCoder::buildTree(counts);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->getItem().frequency, 40);
  EXPECT_EQ(root->getLeftChildPtr()->getItem().symbol, 'E');
  EXPECT_EQ(root->getRightChildPtr()->getItem().frequency, 25);
}

TEST(CodeTableTest, ABRACADABRA) {
  HuffmanCoder coder("ABRACADABRA");
  CodeTable expected = {{'A', "0"}, {'B', "110"}, {'C', "100"}, {'D', "101"}, {'R', "111"}};
  EXPECT_EQ(coder.getCodeTable(), expected);
}

TEST(CodeTableTest, HeightAndLeavesOfABRACADABRA) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.getHeight(), 4);
  EXPECT_EQ(coder.getNumberOfLeaves(), 5);
}

TEST(CodeTableTest, FourEqualCountsSplitEvenly) {
  HuffmanCoder coder("abcd");
  CodeTable expected = {{'a', "00"}, {'b', "01"}, {'c', "10"}, {'d', "11"}};
  EXPECT_EQ(coder.getCodeTable(), expected);
  EXPECT_EQ(coder.getHeight(), 3);
}

TEST(CodeTableTest, TwoSymbolsGetOneBitEach) {
  HuffmanCoder coder("aaab");
  CodeTable expected = {{'b', "0"}, {'a', "1"}};
  EXPECT_EQ(coder.getCodeTable(), expected);
  EXPECT_EQ(coder.getHeight(), 2);
}

TEST(CodeTableTest, OneSymbolGetsTheCodeZero) {
  HuffmanCoder coder("zzzz");
  CodeTable expected = {{'z', "0"}};
  EXPECT_EQ(coder.getCodeTable(), expected);
  EXPECT_EQ(coder.getHeight(), 1);
  EXPECT_EQ(coder.getNumberOfLeaves(), 1);
}

TEST(CodeTableTest, NoCodeIsThePrefixOfAnother) {
  HuffmanCoder coder("the quick brown fox jumps over the lazy dog");
  const CodeTable& table = coder.getCodeTable();
  for (const auto& a : table) {
    for (const auto& b : table) {
      if (a.first != b.first) {
        EXPECT_NE(b.second.compare(0, a.second.size(), a.second), 0)
            << "code of '" << a.first << "' is a prefix of the code of '"
            << b.first << "'";
      }
    }
  }
}

TEST(CodeTableTest, CommonSymbolsGetShorterOrEqualCodes) {
  HuffmanCoder coder("aaaaaaaabbbbccd");
  const CodeTable& table = coder.getCodeTable();
  EXPECT_LE(table.at('a').size(), table.at('b').size());
  EXPECT_LE(table.at('b').size(), table.at('c').size());
  EXPECT_LE(table.at('c').size(), table.at('d').size());
}

}  // namespace
