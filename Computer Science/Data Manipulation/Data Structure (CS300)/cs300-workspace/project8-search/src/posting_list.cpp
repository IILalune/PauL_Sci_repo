/**
 * @file posting_list.cpp
 * @brief Implementation of PostingList. Provided.
 */
#include "posting_list.h"

#include <algorithm>

void PostingList::add(int documentId) {
  if (ids.empty() || ids.back() != documentId) {
    ids.push_back(documentId);
  }
}

bool PostingList::contains(int documentId) const {
  return std::binary_search(ids.begin(), ids.end(), documentId);
}

int PostingList::size() const { return static_cast<int>(ids.size()); }

bool PostingList::isEmpty() const { return ids.empty(); }

const std::vector<int>& PostingList::getIds() const { return ids; }

PostingList PostingList::intersect(const PostingList& other) const {
  // Merge two sorted lists: advance the one with the smaller number.
  PostingList result;
  std::size_t i = 0;
  std::size_t j = 0;
  while (i < ids.size() && j < other.ids.size()) {
    if (ids[i] < other.ids[j]) {
      i++;
    } else if (ids[i] > other.ids[j]) {
      j++;
    } else {
      result.ids.push_back(ids[i]);
      i++;
      j++;
    }
  }
  return result;
}
