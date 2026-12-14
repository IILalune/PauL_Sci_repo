/**
 * @file search_engine.cpp
 * @brief Implementation of SearchEngine.
 */
#include "search_engine.h"

#include <stdexcept>

#include "text_io.h"

void SearchEngine::addDocument(const std::string& name,
                                const std::string& text) {
  // ADD YOUR CODE HERE: give the document the next number, remember its name,
  // and for each word of the text, make sure the word's PostingList has this
  // document number. Use index.find() to avoid copying a PostingList.
  int documentId = getNumberOfDocuments();
  std::vector<std::string> words = tokenize(text);
  documentNames.push_back(name);

  for (const std::string& word : words) {
    PostingList* documents = index.find(word);
    if (documents == nullptr) {
      PostingList newList;
      newList.add(documentId);
      index.add(word, newList);
    } else {
      documents->add(documentId);
    }
  }
}

std::vector<std::string> SearchEngine::search(const std::string& query) const {
  // ADD YOUR CODE HERE: look up each word of the query, intersect the
  // PostingLists, and return the names of the documents left. A word that is
  // not in the index means no document matches.
  std::vector<std::string> words = tokenize(query);
  if (words.empty()) {
    throw std::invalid_argument("SearchEngine::search(): query has no words");
  }

  const PostingList* firstList = index.find(words.front());
  if (firstList == nullptr) {
    return {};
  }

  PostingList matches = *firstList;
  for (std::size_t i = 1; i < words.size(); i++) {
    const PostingList* documents = index.find(words[i]);
    if (documents == nullptr) {
      return {};
    }

    matches = matches.intersect(*documents);
    if (matches.isEmpty()) {
      return {};
    }
  }

  std::vector<std::string> names;
  for (int documentId : matches.getIds()) {
    names.push_back(documentNames[documentId]);
  }
  return names;
}
