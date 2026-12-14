/**
 * @file posting_list.h
 * @brief The documents that contain one word, as a sorted list of document numbers.
 */
#ifndef POSTING_LIST_H_
#define POSTING_LIST_H_

#include <vector>

/**
 * The set of documents that contain one word, stored as document numbers in
 * increasing order, with no repeats.
 */
class PostingList {
 public:
  /**
   * Adds a document number. Document numbers must be added in non-decreasing
   * order (the search engine numbers documents 0, 1, 2, ... as it adds them).
   * Adding the same number as the last one added is ignored.
   */
  void add(int documentId);

  /** @return true if documentId is in the list. */
  bool contains(int documentId) const;

  /** @return the number of documents in the list. */
  int size() const;

  bool isEmpty() const;

  /** @return the document numbers, in increasing order. */
  const std::vector<int>& getIds() const;

  /** @return a new list with the document numbers that are in both lists. */
  PostingList intersect(const PostingList& other) const;

 private:
  std::vector<int> ids;
};

#endif  // POSTING_LIST_H_
