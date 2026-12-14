#include <vector>

#include <gtest/gtest.h>

#include "posting_list.h"

TEST(PostingListTest, NewListIsEmpty) {
  PostingList list;
  EXPECT_TRUE(list.isEmpty());
  EXPECT_EQ(list.size(), 0);
}

TEST(PostingListTest, AddKeepsIncreasingOrderAndIgnoresRepeatOfLast) {
  PostingList list;
  list.add(0);
  list.add(0);
  list.add(3);
  list.add(3);
  list.add(7);
  EXPECT_EQ(list.getIds(), (std::vector<int>{0, 3, 7}));
  EXPECT_TRUE(list.contains(3));
  EXPECT_FALSE(list.contains(4));
}

TEST(PostingListTest, IntersectKeepsNumbersInBothLists) {
  PostingList a;
  PostingList b;
  for (int id : {1, 3, 5, 8}) {
    a.add(id);
  }
  for (int id : {2, 3, 8, 9}) {
    b.add(id);
  }
  EXPECT_EQ(a.intersect(b).getIds(), (std::vector<int>{3, 8}));
  EXPECT_EQ(b.intersect(a).getIds(), (std::vector<int>{3, 8}));
}

TEST(PostingListTest, IntersectWithEmptyListIsEmpty) {
  PostingList a;
  a.add(1);
  PostingList empty;
  EXPECT_TRUE(a.intersect(empty).isEmpty());
}
