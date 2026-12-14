/**
 * @file additional_tests.cpp
 * @brief Tests that rehashing preserves storage and that an empty document
 *        still receives a document number.
 */
#include <gtest/gtest.h>

#include "hashed_map.h"
#include "search_engine.h"

// ADD YOUR TESTS HERE, for example:
// TEST(AdditionalTest, DescribeWhatYouAreTesting) {
//   ...
// }

TEST(AdditionalTest, TwoRehashesKeepTheOriginalItemAddress) {
  HashedMap<int, std::string> counts(2);
  counts.add("first", 1);
  int* firstItem = counts.find("first");
  ASSERT_NE(firstItem, nullptr);

  counts.add("second", 2);
  counts.add("third", 3);
  EXPECT_EQ(counts.getTableSize(), 5);

  counts.add("fourth", 4);
  counts.add("fifth", 5);
  counts.add("sixth", 6);
  EXPECT_EQ(counts.getTableSize(), 11);
  EXPECT_EQ(counts.find("first"), firstItem);
  EXPECT_EQ(counts.getItem("first"), 1);
  EXPECT_EQ(counts.getNumberOfItems(), 6);
}

TEST(AdditionalTest, EmptyDocumentDoesNotShiftMatchingNames) {
  SearchEngine engine;
  engine.addDocument("first.txt", "stack");
  engine.addDocument("empty.txt", "?!...");
  engine.addDocument("last.txt", "stack queue queue");

  EXPECT_EQ(engine.getNumberOfDocuments(), 3);
  const PostingList* queueDocuments = engine.getIndex().find("queue");
  ASSERT_NE(queueDocuments, nullptr);
  EXPECT_EQ(queueDocuments->getIds(), std::vector<int>{2});
  EXPECT_EQ(engine.search("QUEUE, stack"), std::vector<std::string>{"last.txt"});
}
