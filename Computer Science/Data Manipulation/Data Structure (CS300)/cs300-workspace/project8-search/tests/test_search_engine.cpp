#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "search_engine.h"
#include "text_io.h"

namespace {

using Names = std::vector<std::string>;

// Three small documents (numbers 0, 1, 2).
SearchEngine makeSmallEngine() {
  SearchEngine engine;
  engine.addDocument("stack.txt",
                     "A stack is last in, first out. Push and pop work at "
                     "the top.");
  engine.addDocument("queue.txt",
                     "A queue is first in, first out. Enqueue at the back "
                     "and dequeue at the front.");
  engine.addDocument("both.txt",
                     "A stack or a queue can be built with a linked chain "
                     "or an array. Chain nodes link.");
  return engine;
}

SearchEngine makeCardsEngine() {
  SearchEngine engine;
  for (const std::string& path : listTextFiles(std::string(DATA_DIR) + "/cards")) {
    engine.addDocument(getFileName(path), readFile(path));
  }
  return engine;
}

}  // namespace

// ---- addDocument() ----

TEST(SearchEngineTest, NewEngineHasNoDocumentsOrWords) {
  SearchEngine engine;
  EXPECT_EQ(engine.getNumberOfDocuments(), 0);
  EXPECT_EQ(engine.getNumberOfWords(), 0);
}

TEST(SearchEngineTest, AddDocumentCountsDocumentsAndDistinctWords) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.getNumberOfDocuments(), 3);
  EXPECT_EQ(engine.getNumberOfWords(), 30);
}

TEST(SearchEngineTest, WordRepeatedInOneDocumentIsListedOnce) {
  SearchEngine engine;
  engine.addDocument("echo.txt", "echo Echo ECHO echo");
  EXPECT_EQ(engine.getNumberOfWords(), 1);
  EXPECT_EQ(engine.getIndex().getItem("echo").size(), 1);
}

TEST(SearchEngineTest, IndexListsDocumentsInTheOrderTheyWereAdded) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.getIndex().getItem("stack").getIds(), (std::vector<int>{0, 2}));
  EXPECT_EQ(engine.getIndex().getItem("first").getIds(), (std::vector<int>{0, 1}));
  EXPECT_EQ(engine.getIndex().getItem("chain").getIds(), (std::vector<int>{2}));
}

// ---- search() ----

TEST(SearchEngineTest, SearchForOneWord) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.search("stack"), (Names{"stack.txt", "both.txt"}));
  EXPECT_EQ(engine.search("queue"), (Names{"queue.txt", "both.txt"}));
  EXPECT_EQ(engine.search("chain"), (Names{"both.txt"}));
}

TEST(SearchEngineTest, SearchForSeveralWordsNeedsAllOfThem) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.search("stack queue"), (Names{"both.txt"}));
  EXPECT_EQ(engine.search("first out"), (Names{"stack.txt", "queue.txt"}));
  EXPECT_EQ(engine.search("a first out is"), (Names{"stack.txt", "queue.txt"}));
}

TEST(SearchEngineTest, SearchIgnoresCaseAndPunctuation) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.search("STACK"), (Names{"stack.txt", "both.txt"}));
  EXPECT_EQ(engine.search("Last, IN... first-out!"), (Names{"stack.txt"}));
}

TEST(SearchEngineTest, WordNotInAnyDocumentGivesNoMatches) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_TRUE(engine.search("zebra").empty());
}

TEST(SearchEngineTest, OneMissingWordGivesNoMatches) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_TRUE(engine.search("stack zebra").empty());
  EXPECT_TRUE(engine.search("zebra stack").empty());
}

TEST(SearchEngineTest, WordsThatNoDocumentHasTogetherGiveNoMatches) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_TRUE(engine.search("push enqueue").empty());
}

TEST(SearchEngineTest, RepeatedWordInQueryIsHarmless) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_EQ(engine.search("stack stack"), (Names{"stack.txt", "both.txt"}));
}

TEST(SearchEngineTest, QueryWithoutWordsThrowsInvalidArgument) {
  SearchEngine engine = makeSmallEngine();
  EXPECT_THROW(engine.search(""), std::invalid_argument);
  EXPECT_THROW(engine.search("  ,.! "), std::invalid_argument);
}

TEST(SearchEngineTest, SearchOnAnEmptyEngineFindsNothing) {
  SearchEngine engine;
  EXPECT_TRUE(engine.search("anything").empty());
}

TEST(SearchEngineTest, ManyDocumentsCauseRehashingAndStillSearchCorrectly) {
  SearchEngine engine;
  for (int i = 0; i < 200; i++) {
    engine.addDocument("doc" + std::to_string(i) + ".txt",
                       "common word" + std::to_string(i));
  }
  EXPECT_EQ(engine.getNumberOfWords(), 201);  // "common" and word0 ... word199
  EXPECT_GT(engine.getIndex().getTableSize(), 11);
  EXPECT_LE(engine.getIndex().getLoadFactor(), 1.0);
  EXPECT_EQ(engine.search("common").size(), 200u);
  EXPECT_EQ(engine.search("common word57"), (Names{"doc57.txt"}));
}

// ---- The data/cards documents ----

TEST(SearchEngineCardsTest, IndexesAllTwentyCards) {
  SearchEngine engine = makeCardsEngine();
  EXPECT_EQ(engine.getNumberOfDocuments(), 20);
  EXPECT_GT(engine.getNumberOfWords(), 300);
  EXPECT_LE(engine.getIndex().getLoadFactor(), 1.0);
}

TEST(SearchEngineCardsTest, SearchFindsTheExpectedCards) {
  SearchEngine engine = makeCardsEngine();
  EXPECT_EQ(engine.search("load factor"),
            (Names{"18_load_factor_and_rehashing.txt"}));
  EXPECT_EQ(engine.search("hash table"),
            (Names{"15_map.txt", "16_hash_functions.txt", "17_collisions.txt",
                   "18_load_factor_and_rehashing.txt"}));
  EXPECT_EQ(engine.search("stack queue"),
            (Names{"01_abstract_data_types.txt", "07_list.txt"}));
  EXPECT_EQ(engine.search("zebra"), Names{});
}
