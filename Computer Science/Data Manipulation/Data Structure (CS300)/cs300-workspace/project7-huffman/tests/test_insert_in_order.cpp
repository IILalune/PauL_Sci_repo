/**
 * @file test_insert_in_order.cpp
 * @brief Tests for HuffmanCoder::insertInOrder().
 */
#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "HuffmanCoder.h"

namespace {

HuffmanNodePtr makeNode(char symbol, int frequency) {
  HuffmanItem item = {symbol, frequency};
  return std::make_shared<BinaryNode<HuffmanItem>>(item);
}

// The symbols of the list, from the front, as one string.
std::string symbolsOf(const LinkedList<HuffmanNodePtr>& list) {
  std::string symbols;
  for (int position = 1; position <= list.getLength(); position++) {
    symbols += list.getEntry(position)->getItem().symbol;
  }
  return symbols;
}

TEST(InsertInOrderTest, IntoEmptyList) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('a', 5));
  EXPECT_EQ(symbolsOf(pending), "a");
}

TEST(InsertInOrderTest, LowestGoesToFront) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('b', 5));
  HuffmanCoder::insertInOrder(pending, makeNode('a', 1));
  EXPECT_EQ(symbolsOf(pending), "ab");
}

TEST(InsertInOrderTest, HighestGoesToEnd) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('a', 1));
  HuffmanCoder::insertInOrder(pending, makeNode('b', 9));
  EXPECT_EQ(symbolsOf(pending), "ab");
}

TEST(InsertInOrderTest, GoesInTheMiddle) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('a', 1));
  HuffmanCoder::insertInOrder(pending, makeNode('c', 9));
  HuffmanCoder::insertInOrder(pending, makeNode('b', 4));
  EXPECT_EQ(symbolsOf(pending), "abc");
}

TEST(InsertInOrderTest, EqualFrequencyGoesAfterTheEqualOnes) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('a', 1));
  HuffmanCoder::insertInOrder(pending, makeNode('b', 2));
  HuffmanCoder::insertInOrder(pending, makeNode('c', 2));
  HuffmanCoder::insertInOrder(pending, makeNode('d', 5));
  HuffmanCoder::insertInOrder(pending, makeNode('x', 2));
  EXPECT_EQ(symbolsOf(pending), "abcxd");
}

TEST(InsertInOrderTest, AllEqualKeepsInsertionOrder) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanCoder::insertInOrder(pending, makeNode('q', 3));
  HuffmanCoder::insertInOrder(pending, makeNode('r', 3));
  HuffmanCoder::insertInOrder(pending, makeNode('s', 3));
  EXPECT_EQ(symbolsOf(pending), "qrs");
}

TEST(InsertInOrderTest, KeepsTheSameNodes) {
  LinkedList<HuffmanNodePtr> pending;
  HuffmanNodePtr node = makeNode('a', 7);
  HuffmanCoder::insertInOrder(pending, node);
  EXPECT_EQ(pending.getEntry(1), node);
}

}  // namespace
