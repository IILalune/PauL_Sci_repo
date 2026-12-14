/**
 * @file hashed_map.cpp
 * @brief Implementation of the HashedMap template.
 *
 * hashed_map.h includes this file at its end (as the textbook does), so do not
 * add it to CMake.
 */
// The guard lets the editor open this file directly without including it twice.
#ifndef HASHED_MAP_IMPLEMENTATION_
#define HASHED_MAP_IMPLEMENTATION_

#include "hashed_map.h"

#include <stdexcept>
#include <utility>

#include "prime_util.h"

// ---- Provided: constructor and simple accessors ----

template <typename ItemType, typename KeyType>
HashedMap<ItemType, KeyType>::HashedMap(int initialTableSize,
                                        double maxLoad)
    : table(nullptr),
      tableSize(initialTableSize),
      itemCount(0),
      maxLoadFactor(maxLoad) {
  if (initialTableSize < 1) {
    throw std::invalid_argument("HashedMap: the table size must be at least 1");
  }
  table = new ChainNode*[tableSize]();  // () sets every bucket to nullptr
}

template <typename ItemType, typename KeyType>
bool HashedMap<ItemType, KeyType>::isEmpty() const {
  return itemCount == 0;
}

template <typename ItemType, typename KeyType>
int HashedMap<ItemType, KeyType>::getNumberOfItems() const {
  return itemCount;
}

template <typename ItemType, typename KeyType>
int HashedMap<ItemType, KeyType>::getTableSize() const {
  return tableSize;
}

template <typename ItemType, typename KeyType>
int HashedMap<ItemType, KeyType>::getChainLength(int bucketIndex) const {
  if (bucketIndex < 0 || bucketIndex >= tableSize) {
    throw std::out_of_range("HashedMap::getChainLength(): bad bucket index");
  }
  int length = 0;
  for (ChainNode* current = table[bucketIndex]; current != nullptr;
       current = current->next) {
    length++;
  }
  return length;
}

template <typename ItemType, typename KeyType>
void HashedMap<ItemType, KeyType>::traverse(void visit(ItemType&)) const {
  for (int i = 0; i < tableSize; i++) {
    for (ChainNode* current = table[i]; current != nullptr;
         current = current->next) {
      visit(*current->entry.getItemPtr());
    }
  }
}

// The non-const find() calls the const one. This is a standard way to avoid
// writing the same search twice.
template <typename ItemType, typename KeyType>
ItemType* HashedMap<ItemType, KeyType>::find(const KeyType& searchKey) {
  return const_cast<ItemType*>(
      static_cast<const HashedMap<ItemType, KeyType>&>(*this).find(searchKey));
}

// ---- Provided: the Rule of 3 ----

// The destructor uses your clear().
template <typename ItemType, typename KeyType>
HashedMap<ItemType, KeyType>::~HashedMap() {
  clear();
  delete[] table;
}

// The copy constructor makes a deep copy: it does not share nodes with other.
template <typename ItemType, typename KeyType>
HashedMap<ItemType, KeyType>::HashedMap(const HashedMap& other)
    : table(nullptr),
      tableSize(other.tableSize),
      itemCount(0),
      maxLoadFactor(other.maxLoadFactor) {
  table = new ChainNode*[tableSize]();
  for (int i = 0; i < tableSize; i++) {
    ChainNode* tail = nullptr;
    for (ChainNode* current = other.table[i]; current != nullptr;
         current = current->next) {
      ChainNode* copy = new ChainNode{current->entry, nullptr};
      if (tail == nullptr) {
        table[i] = copy;
      } else {
        tail->next = copy;
      }
      tail = copy;
      itemCount++;
    }
  }
}

// Copy assignment: make a copy, then swap it with this map. The copy takes the
// old nodes and table with it and frees them when it goes out of scope.
template <typename ItemType, typename KeyType>
HashedMap<ItemType, KeyType>& HashedMap<ItemType, KeyType>::operator=(
    const HashedMap& other) {
  if (this != &other) {
    HashedMap copy(other);
    std::swap(table, copy.table);
    std::swap(tableSize, copy.tableSize);
    std::swap(itemCount, copy.itemCount);
    std::swap(maxLoadFactor, copy.maxLoadFactor);
  }
  return *this;
}

// ---- Your code: the hash function and clear() ----

/** Compresses the hash code of the key into a bucket number. */
template <typename ItemType, typename KeyType>
int HashedMap<ItemType, KeyType>::getHashIndex(const KeyType& searchKey) const {
  // ADD YOUR CODE HERE
  return static_cast<int>(hashCode(searchKey) % tableSize);
}

template <typename ItemType, typename KeyType>
void HashedMap<ItemType, KeyType>::clear() {
  // ADD YOUR CODE HERE: delete every node, set every bucket to nullptr, and
  // set itemCount to 0. The table itself stays the same size.
  for (int bucketIndex = 0; bucketIndex < tableSize; bucketIndex++) {
    ChainNode* current = table[bucketIndex];
    while (current != nullptr) {
      ChainNode* nextNode = current->next;
      delete current;
      current = nextNode;
    }
    table[bucketIndex] = nullptr;
  }
  itemCount = 0;
}

// ---- Your code: the Map operations ----

template <typename ItemType, typename KeyType>
const ItemType* HashedMap<ItemType, KeyType>::find(
    const KeyType& searchKey) const {
  // ADD YOUR CODE HERE: look only at the chain of the key's bucket.
  int bucketIndex = getHashIndex(searchKey);
  ChainNode* current = table[bucketIndex];

  while (current != nullptr) {
    if (current->entry.getKey() == searchKey) {
      return current->entry.getItemPtr();
    }
    current = current->next;
  }
  return nullptr;
}

template <typename ItemType, typename KeyType>
bool HashedMap<ItemType, KeyType>::contains(const KeyType& searchKey) const {
  // ADD YOUR CODE HERE
  return find(searchKey) != nullptr;
}

template <typename ItemType, typename KeyType>
ItemType HashedMap<ItemType, KeyType>::getItem(const KeyType& searchKey) const {
  // ADD YOUR CODE HERE
  const ItemType* item = find(searchKey);
  if (item == nullptr) {
    throw std::out_of_range("HashedMap::getItem(): key not found");
  }
  return *item;
}

template <typename ItemType, typename KeyType>
bool HashedMap<ItemType, KeyType>::add(const KeyType& searchKey,
                                       const ItemType& newItem) {
  // ADD YOUR CODE HERE: return false for a key already in the map. Otherwise
  // add a new node at the END of the key's chain, increase itemCount by one, and
  // rehash if the load factor is now above maxLoadFactor.
  int bucketIndex = getHashIndex(searchKey);
  ChainNode* current = table[bucketIndex];
  ChainNode* lastNode = nullptr;

  while (current != nullptr) {
    if (current->entry.getKey() == searchKey) {
      return false;
    }
    lastNode = current;
    current = current->next;
  }

  ChainNode* newNode = new ChainNode{Entry<ItemType, KeyType>(searchKey, newItem),
                                    nullptr};
  if (lastNode == nullptr) {
    table[bucketIndex] = newNode;
  } else {
    lastNode->next = newNode;
  }
  itemCount++;

  if (getLoadFactor() > maxLoadFactor) {
    rehash();
  }
  return true;
}

template <typename ItemType, typename KeyType>
bool HashedMap<ItemType, KeyType>::remove(const KeyType& searchKey) {
  // ADD YOUR CODE HERE: unlink the node from its chain (it may be the first,
  // a middle, or the last node), delete it, and decrease itemCount by one.
  int bucketIndex = getHashIndex(searchKey);
  ChainNode* current = table[bucketIndex];
  ChainNode* previous = nullptr;

  while (current != nullptr) {
    if (current->entry.getKey() == searchKey) {
      if (previous == nullptr) {
        table[bucketIndex] = current->next;
      } else {
        previous->next = current->next;
      }
      delete current;
      itemCount--;
      return true;
    }
    previous = current;
    current = current->next;
  }
  return false;
}

template <typename ItemType, typename KeyType>
void HashedMap<ItemType, KeyType>::rehash() {
  // ADD YOUR CODE HERE: allocate a table of nextPrime(2 * tableSize) buckets
  // and put every existing node into it (the indexes change with the table
  // size, so compute each one again). Relink the nodes: do not copy entries.
  // Then free the old table. itemCount does not change.
  int newTableSize = nextPrime(2 * tableSize);
  ChainNode** newTable = new ChainNode*[newTableSize]();

  for (int bucketIndex = 0; bucketIndex < tableSize; bucketIndex++) {
    ChainNode* current = table[bucketIndex];
    while (current != nullptr) {
      // Save the old link before moving the node to its new chain.
      ChainNode* nextNode = current->next;
      int newIndex = static_cast<int>(
          hashCode(current->entry.getKey()) % newTableSize);
      current->next = newTable[newIndex];
      newTable[newIndex] = current;
      current = nextNode;
    }
  }

  delete[] table;
  table = newTable;
  tableSize = newTableSize;
}

// ---- Your code: statistics ----

template <typename ItemType, typename KeyType>
double HashedMap<ItemType, KeyType>::getLoadFactor() const {
  // ADD YOUR CODE HERE
  return static_cast<double>(itemCount) / tableSize;
}

template <typename ItemType, typename KeyType>
int HashedMap<ItemType, KeyType>::getLongestChain() const {
  // ADD YOUR CODE HERE
  int longestChain = 0;
  for (int bucketIndex = 0; bucketIndex < tableSize; bucketIndex++) {
    int chainLength = getChainLength(bucketIndex);
    if (chainLength > longestChain) {
      longestChain = chainLength;
    }
  }
  return longestChain;
}

#endif  // HASHED_MAP_IMPLEMENTATION_
