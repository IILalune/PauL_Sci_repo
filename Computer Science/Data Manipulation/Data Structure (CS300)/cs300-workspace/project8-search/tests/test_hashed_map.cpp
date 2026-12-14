#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "hashed_map.h"

// Contacts used in the tests. In a table of 11 buckets their indexes are
// Ana 5, Ben 7, Cam 7, Dee 6, Eli 0. "Ann" is also in bucket 7, so Ben, Cam,
// and Ann share a chain. In a table of 23 buckets: Ana 8, Ben 13, Cam 21,
// Dee 17, Eli 3.
using ContactMap = HashedMap<std::string, std::string>;

namespace {

std::vector<std::string> visited;

void recordItem(std::string& item) { visited.push_back(item); }

void appendBang(std::string& item) { item += "!"; }

ContactMap makeContactMap() {
  ContactMap contacts;
  contacts.add("Ana", "555-0101");
  contacts.add("Ben", "555-0102");
  contacts.add("Dee", "555-0104");
  contacts.add("Eli", "555-0105");
  return contacts;
}

}  // namespace

// ---- Basics ----

TEST(HashedMapTest, NewMapIsEmpty) {
  ContactMap contacts;
  EXPECT_TRUE(contacts.isEmpty());
  EXPECT_EQ(contacts.getNumberOfItems(), 0);
  EXPECT_EQ(contacts.getTableSize(), 11);
  EXPECT_DOUBLE_EQ(contacts.getLoadFactor(), 0.0);
  EXPECT_EQ(contacts.getLongestChain(), 0);
}

TEST(HashedMapTest, ConstructorRejectsTableSizeBelowOne) {
  EXPECT_THROW(ContactMap(0), std::invalid_argument);
}

TEST(HashedMapTest, AddNewKeyReturnsTrue) {
  ContactMap contacts;
  EXPECT_TRUE(contacts.add("Ana", "555-0101"));
  EXPECT_FALSE(contacts.isEmpty());
  EXPECT_EQ(contacts.getNumberOfItems(), 1);
}

TEST(HashedMapTest, AddDuplicateKeyReturnsFalseAndKeepsOldItem) {
  ContactMap contacts;
  contacts.add("Ben", "555-0102");
  EXPECT_FALSE(contacts.add("Ben", "555-0199"));
  EXPECT_EQ(contacts.getNumberOfItems(), 1);
  EXPECT_EQ(contacts.getItem("Ben"), "555-0102");
}

TEST(HashedMapTest, GetItemReturnsTheItem) {
  ContactMap contacts = makeContactMap();
  EXPECT_EQ(contacts.getItem("Ana"), "555-0101");
  EXPECT_EQ(contacts.getItem("Eli"), "555-0105");
}

TEST(HashedMapTest, GetItemOfMissingKeyThrowsOutOfRange) {
  ContactMap contacts = makeContactMap();
  EXPECT_THROW(contacts.getItem("Zed"), std::out_of_range);
}

TEST(HashedMapTest, ContainsFindsOnlyKeysInTheMap) {
  ContactMap contacts = makeContactMap();
  EXPECT_TRUE(contacts.contains("Dee"));
  EXPECT_FALSE(contacts.contains("Cam"));
  EXPECT_FALSE(contacts.contains(""));
}

// ---- find() ----

TEST(HashedMapTest, FindReturnsPointerToStoredItem) {
  ContactMap contacts = makeContactMap();
  std::string* itemPtr = contacts.find("Ana");
  ASSERT_NE(itemPtr, nullptr);
  EXPECT_EQ(*itemPtr, "555-0101");
  *itemPtr = "555-9999";  // changes the item in the map, not a copy
  EXPECT_EQ(contacts.getItem("Ana"), "555-9999");
}

TEST(HashedMapTest, FindOfMissingKeyReturnsNullptr) {
  ContactMap contacts = makeContactMap();
  EXPECT_EQ(contacts.find("Zed"), nullptr);
}

TEST(HashedMapTest, ConstFindReturnsConstPointer) {
  const ContactMap contacts = makeContactMap();
  const std::string* itemPtr = contacts.find("Eli");
  ASSERT_NE(itemPtr, nullptr);
  EXPECT_EQ(*itemPtr, "555-0105");
  EXPECT_EQ(contacts.find("Zed"), nullptr);
}

// ---- Buckets and collisions ----

TEST(HashedMapTest, KeysGoToTheBucketOfTheirHashIndex) {
  ContactMap contacts = makeContactMap();
  EXPECT_EQ(contacts.getChainLength(5), 1);  // Ana
  EXPECT_EQ(contacts.getChainLength(7), 1);  // Ben
  EXPECT_EQ(contacts.getChainLength(6), 1);  // Dee
  EXPECT_EQ(contacts.getChainLength(0), 1);  // Eli
  EXPECT_EQ(contacts.getChainLength(1), 0);
  EXPECT_EQ(contacts.getLongestChain(), 1);
}

TEST(HashedMapTest, CollidingKeysShareAChain) {
  ContactMap contacts = makeContactMap();
  contacts.add("Cam", "555-0103");  // Cam also hashes to 7, behind Ben
  EXPECT_EQ(contacts.getChainLength(7), 2);
  EXPECT_EQ(contacts.getLongestChain(), 2);
  EXPECT_EQ(contacts.getItem("Ben"), "555-0102");
  EXPECT_EQ(contacts.getItem("Cam"), "555-0103");
}

TEST(HashedMapTest, ThreeCollidingKeysAreAllRetrievable) {
  ContactMap contacts;
  contacts.add("Ben", "b");
  contacts.add("Cam", "c");
  contacts.add("Ann", "a");
  EXPECT_EQ(contacts.getChainLength(7), 3);
  EXPECT_EQ(contacts.getItem("Ben"), "b");
  EXPECT_EQ(contacts.getItem("Cam"), "c");
  EXPECT_EQ(contacts.getItem("Ann"), "a");
}

TEST(HashedMapTest, AddPutsANewEntryAtTheEndOfItsChain) {
  ContactMap contacts;
  contacts.add("Ben", "b");
  contacts.add("Cam", "c");
  contacts.add("Ann", "a");
  visited.clear();
  contacts.traverse(recordItem);  // buckets in order, each chain front to back
  EXPECT_EQ(visited, (std::vector<std::string>{"b", "c", "a"}));
}

TEST(HashedMapTest, TraverseVisitsEveryItemAndCanChangeThem) {
  ContactMap contacts = makeContactMap();
  visited.clear();
  contacts.traverse(recordItem);
  EXPECT_EQ(visited.size(), 4u);
  contacts.traverse(appendBang);
  EXPECT_EQ(contacts.getItem("Ana"), "555-0101!");
}

// ---- remove() ----

TEST(HashedMapTest, RemoveOnlyEntryOfAChain) {
  ContactMap contacts = makeContactMap();
  EXPECT_TRUE(contacts.remove("Ana"));
  EXPECT_FALSE(contacts.contains("Ana"));
  EXPECT_EQ(contacts.getNumberOfItems(), 3);
  EXPECT_EQ(contacts.getChainLength(5), 0);
}

TEST(HashedMapTest, RemoveFirstEntryOfAChain) {
  ContactMap contacts;
  contacts.add("Ben", "b");
  contacts.add("Cam", "c");
  contacts.add("Ann", "a");
  EXPECT_TRUE(contacts.remove("Ben"));
  EXPECT_EQ(contacts.getChainLength(7), 2);
  EXPECT_FALSE(contacts.contains("Ben"));
  EXPECT_EQ(contacts.getItem("Cam"), "c");
  EXPECT_EQ(contacts.getItem("Ann"), "a");
}

TEST(HashedMapTest, RemoveMiddleEntryOfAChain) {
  ContactMap contacts;
  contacts.add("Ben", "b");
  contacts.add("Cam", "c");
  contacts.add("Ann", "a");
  EXPECT_TRUE(contacts.remove("Cam"));
  EXPECT_EQ(contacts.getChainLength(7), 2);
  EXPECT_FALSE(contacts.contains("Cam"));
  EXPECT_EQ(contacts.getItem("Ben"), "b");
  EXPECT_EQ(contacts.getItem("Ann"), "a");
}

TEST(HashedMapTest, RemoveLastEntryOfAChain) {
  ContactMap contacts;
  contacts.add("Ben", "b");
  contacts.add("Cam", "c");
  contacts.add("Ann", "a");
  EXPECT_TRUE(contacts.remove("Ann"));
  EXPECT_EQ(contacts.getChainLength(7), 2);
  EXPECT_FALSE(contacts.contains("Ann"));
  EXPECT_EQ(contacts.getItem("Ben"), "b");
  EXPECT_EQ(contacts.getItem("Cam"), "c");
}

TEST(HashedMapTest, RemoveMissingKeyReturnsFalse) {
  ContactMap contacts = makeContactMap();
  EXPECT_FALSE(contacts.remove("Zed"));
  EXPECT_EQ(contacts.getNumberOfItems(), 4);
}

TEST(HashedMapTest, RemovedKeyCanBeAddedAgain) {
  ContactMap contacts = makeContactMap();
  contacts.remove("Ben");
  EXPECT_TRUE(contacts.add("Ben", "555-0199"));
  EXPECT_EQ(contacts.getItem("Ben"), "555-0199");
  EXPECT_EQ(contacts.getNumberOfItems(), 4);
}

// ---- Load factor and rehashing ----

TEST(HashedMapTest, LoadFactorIsItemsOverBuckets) {
  ContactMap contacts = makeContactMap();
  contacts.add("Cam", "555-0103");
  EXPECT_NEAR(contacts.getLoadFactor(), 5.0 / 11.0, 1e-9);
}

TEST(HashedMapTest, NoRehashWhileLoadFactorIsAtMostTheMaximum) {
  ContactMap contacts;  // 11 buckets, maximum load factor 1.0
  for (int i = 0; i < 11; i++) {
    contacts.add("key" + std::to_string(i), "item");
  }
  EXPECT_EQ(contacts.getTableSize(), 11);
  EXPECT_DOUBLE_EQ(contacts.getLoadFactor(), 1.0);
}

TEST(HashedMapTest, RehashWhenLoadFactorExceedsTheMaximum) {
  ContactMap contacts;
  for (int i = 0; i < 12; i++) {
    contacts.add("key" + std::to_string(i), "item" + std::to_string(i));
  }
  EXPECT_EQ(contacts.getTableSize(), 23);  // nextPrime(2 * 11)
  EXPECT_EQ(contacts.getNumberOfItems(), 12);
  for (int i = 0; i < 12; i++) {
    EXPECT_EQ(contacts.getItem("key" + std::to_string(i)),
              "item" + std::to_string(i));
  }
}

TEST(HashedMapTest, RehashRecomputesIndexes) {
  ContactMap contacts(11, 0.4);  // the 5th add makes the load factor 5/11
  contacts.add("Ana", "555-0101");
  contacts.add("Ben", "555-0102");
  contacts.add("Cam", "555-0103");
  contacts.add("Dee", "555-0104");
  EXPECT_EQ(contacts.getTableSize(), 11);
  contacts.add("Eli", "555-0105");
  EXPECT_EQ(contacts.getTableSize(), 23);
  EXPECT_EQ(contacts.getChainLength(8), 1);   // Ana
  EXPECT_EQ(contacts.getChainLength(13), 1);  // Ben
  EXPECT_EQ(contacts.getChainLength(21), 1);  // Cam
  EXPECT_EQ(contacts.getChainLength(17), 1);  // Dee
  EXPECT_EQ(contacts.getChainLength(3), 1);   // Eli
  EXPECT_EQ(contacts.getLongestChain(), 1);   // Ben and Cam no longer collide
}

TEST(HashedMapTest, MaximumLoadFactorParameterIsUsed) {
  ContactMap contacts(5, 2.0);
  for (int i = 0; i < 10; i++) {
    contacts.add("key" + std::to_string(i), "item");
  }
  EXPECT_EQ(contacts.getTableSize(), 5);  // load factor 2.0 is not above 2.0
  contacts.add("key10", "item");
  EXPECT_EQ(contacts.getTableSize(), 11);  // nextPrime(2 * 5)
}

TEST(HashedMapTest, ManyRehashesKeepEveryEntry) {
  ContactMap contacts;
  for (int i = 0; i < 1000; i++) {
    EXPECT_TRUE(contacts.add("word" + std::to_string(i), std::to_string(i)));
  }
  EXPECT_EQ(contacts.getNumberOfItems(), 1000);
  EXPECT_EQ(contacts.getTableSize(), 1597);  // 11, 23, 47, 97, 197, 397, 797, 1597
  EXPECT_LE(contacts.getLoadFactor(), 1.0);
  for (int i = 0; i < 1000; i++) {
    EXPECT_EQ(contacts.getItem("word" + std::to_string(i)), std::to_string(i));
  }
  EXPECT_FALSE(contacts.contains("word1000"));
}

// ---- clear() and the Rule of 3 ----

TEST(HashedMapTest, ClearRemovesEveryItem) {
  ContactMap contacts = makeContactMap();
  contacts.clear();
  EXPECT_TRUE(contacts.isEmpty());
  EXPECT_FALSE(contacts.contains("Ana"));
  EXPECT_EQ(contacts.getTableSize(), 11);
  EXPECT_EQ(contacts.getLongestChain(), 0);
  EXPECT_TRUE(contacts.add("Ana", "555-0101"));  // still usable
}

TEST(HashedMapTest, CopyConstructorMakesAnIndependentCopy) {
  ContactMap original = makeContactMap();
  original.add("Cam", "555-0103");
  ContactMap copy(original);
  EXPECT_EQ(copy.getNumberOfItems(), 5);
  EXPECT_EQ(copy.getTableSize(), 11);
  EXPECT_EQ(copy.getChainLength(7), 2);
  EXPECT_EQ(copy.getItem("Cam"), "555-0103");

  original.remove("Ben");
  std::string* anaPtr = original.find("Ana");
  ASSERT_NE(anaPtr, nullptr);
  *anaPtr = "changed";
  EXPECT_EQ(copy.getItem("Ben"), "555-0102");
  EXPECT_EQ(copy.getItem("Ana"), "555-0101");

  copy.remove("Eli");
  EXPECT_TRUE(original.contains("Eli"));
}

TEST(HashedMapTest, CopyAssignmentReplacesTheContentsWithACopy) {
  ContactMap source = makeContactMap();
  ContactMap target;
  target.add("Zed", "555-0199");
  target = source;
  EXPECT_FALSE(target.contains("Zed"));
  EXPECT_EQ(target.getNumberOfItems(), 4);
  EXPECT_EQ(target.getItem("Dee"), "555-0104");

  source.remove("Dee");
  EXPECT_EQ(target.getItem("Dee"), "555-0104");
}

TEST(HashedMapTest, SelfAssignmentKeepsTheContents) {
  ContactMap contacts = makeContactMap();
  ContactMap& same = contacts;
  contacts = same;
  EXPECT_EQ(contacts.getNumberOfItems(), 4);
  EXPECT_EQ(contacts.getItem("Eli"), "555-0105");
}

TEST(HashedMapTest, CopyOfARehashedMapKeepsItsTableSize) {
  ContactMap contacts;
  for (int i = 0; i < 30; i++) {
    contacts.add("key" + std::to_string(i), "item");
  }
  ContactMap copy(contacts);
  EXPECT_EQ(copy.getTableSize(), contacts.getTableSize());
  EXPECT_EQ(copy.getNumberOfItems(), 30);
}

// ---- Other item types ----

TEST(HashedMapTest, WorksWithIntItems) {
  HashedMap<int, std::string> counts;  // item type first, then key type
  counts.add("hash", 3);
  int* countPtr = counts.find("hash");
  ASSERT_NE(countPtr, nullptr);
  ++*countPtr;
  EXPECT_EQ(counts.getItem("hash"), 4);
}
