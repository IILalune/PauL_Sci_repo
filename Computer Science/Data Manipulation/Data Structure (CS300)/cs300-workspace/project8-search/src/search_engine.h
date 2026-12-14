/**
 * @file search_engine.h
 * @brief A search engine that finds the documents containing all the words of a query.
 */
#ifndef SEARCH_ENGINE_H_
#define SEARCH_ENGINE_H_

#include <string>
#include <vector>

#include "hashed_map.h"
#include "posting_list.h"

/**
 * A simple search engine. It keeps an inverted index: a map from each word to
 * the PostingList of the documents that contain it. A search then looks up
 * each word of the query instead of scanning every document.
 */
class SearchEngine {
 public:
  /** Creates an engine with no documents. */
  SearchEngine() = default;

  /**
   * Adds a document to the index. The document gets the next document number
   * (0 for the first document added, then 1, 2, ...). Words are found with
   * tokenize() from text_io.h. A word that appears several times in the
   * document counts once.
   *
   * @param[in] name the name of the document, such as its file name
   * @param[in] text the contents of the document
   */
  void addDocument(const std::string& name, const std::string& text);

  /**
   * Finds the documents that contain every word of the query.
   *
   * @param[in] query the words to look for, separated by anything that is not a
   *     letter or digit; case does not matter
   * @return the names of the matching documents, in the order they were added
   *     (empty if none match)
   * @throw std::invalid_argument if the query has no words
   */
  std::vector<std::string> search(const std::string& query) const;

  /** @return the number of documents added. */
  int getNumberOfDocuments() const { return static_cast<int>(documentNames.size()); }

  /** @return the number of distinct words in the index. */
  int getNumberOfWords() const { return index.getNumberOfItems(); }

  /** @return the index, for reporting statistics. */
  const HashedMap<PostingList, std::string>& getIndex() const { return index; }

 private:
  HashedMap<PostingList, std::string> index;  // word -> documents with the word
  std::vector<std::string> documentNames;     // document number -> name
};

#endif  // SEARCH_ENGINE_H_
