/**
 * @file hashed_map.h
 * @brief The Map ADT implemented as a hash table with separate chaining.
 */
#ifndef HASHED_MAP_H_
#define HASHED_MAP_H_

#include "entry.h"
#include "hash_code.h"
#include "map_interface.h"

/**
 * The Map ADT implemented as a hash table with separate chaining.
 *
 * - The table is an array of buckets; each bucket is a chain of ChainNodes
 *   whose keys have the same index. An empty bucket is nullptr.
 * - The index of a key is hashCode(key) % tableSize.
 * - A new entry goes at the END of its chain (keys are distinct, so add() searches the whole chain first).
 * - After an add(), if the load factor is above the maximum load factor, the
 *   table is rehashed into a table of size nextPrime(2 * tableSize).
 *
 * The key type needs operator== and a hashCode() function (see hash_code.h).
 *
 * @tparam ItemType the type of the items
 * @tparam KeyType the type of the search keys
 */
template <typename ItemType, typename KeyType>
class HashedMap : public MapInterface<ItemType, KeyType> {
 public:
  static const int DEFAULT_TABLE_SIZE = 11;
  static constexpr double DEFAULT_MAX_LOAD_FACTOR = 1.0;

  /**
   * Creates an empty map.
   *
   * @param[in] initialTableSize the number of buckets (at least 1)
   * @param[in] maxLoadFactor the load factor above which the table is rehashed
   * @throw std::invalid_argument if initialTableSize is less than 1
   */
  explicit HashedMap(int initialTableSize = DEFAULT_TABLE_SIZE,
                     double maxLoadFactor = DEFAULT_MAX_LOAD_FACTOR);

  /** Copy constructor: a deep copy (the Rule of 3). Provided. */
  HashedMap(const HashedMap& other);

  /** Copy assignment: a deep copy (the Rule of 3). Provided. */
  HashedMap& operator=(const HashedMap& other);

  /** Destructor: frees every node and the table (the Rule of 3). Provided; it calls your clear(). */
  ~HashedMap() override;

  // The MapInterface operations. See map_interface.h for what each one does.
  bool isEmpty() const override;
  int getNumberOfItems() const override;
  bool add(const KeyType& searchKey, const ItemType& newItem) override;
  bool remove(const KeyType& searchKey) override;
  void clear() override;
  ItemType getItem(const KeyType& searchKey) const override;
  bool contains(const KeyType& searchKey) const override;
  void traverse(void visit(ItemType&)) const override;

  /**
   * Finds the item with a key without copying it.
   *
   * Unlike getItem(), which returns a copy of the item (and throws if the key
   * is missing), find() returns the address of the item inside the map, so a
   * client can read or change it without copying it, and gets nullptr for a
   * missing key. The search engine uses find() so that adding a document to a
   * word's PostingList does not copy the list. There are two versions: a const
   * one that returns a pointer to a const item (you write it), and a non-const
   * one (provided) that calls it.
   *
   * @param[in] searchKey the key to look for
   * @return a pointer to the item stored in the map, or nullptr if the key is
   *     not in the map. The pointer stays valid until the next add(),
   *     remove(), or clear() on the map.
   */
  const ItemType* find(const KeyType& searchKey) const;

  /** Same as above, but the item can be changed through the pointer. */
  ItemType* find(const KeyType& searchKey);

  /** @return the number of buckets. */
  int getTableSize() const;

  /** @return the number of items divided by the number of buckets. */
  double getLoadFactor() const;

  /**
   * @param[in] bucketIndex a bucket number, from 0 to getTableSize() - 1
   * @return the number of entries in that bucket's chain
   * @throw std::out_of_range if bucketIndex is not a bucket number
   */
  int getChainLength(int bucketIndex) const;

  /** @return the length of the longest chain (0 for an empty map). */
  int getLongestChain() const;

 private:
  /**
   * One node of a chain. It is like the Node class we use for linked chains, with two
   * differences: it holds an Entry (a key and its item), and its data members
   * are public so that you can write node->next and node->entry directly. We do
   * not use Node because Node::getItem() returns a copy, and find() must hand
   * out a pointer to the stored item. Create nodes with new and release them
   * with delete. For example: new ChainNode{Entry<ItemType, KeyType>(key, item),
   * nullptr}.
   */
  struct ChainNode {
    Entry<ItemType, KeyType> entry;
    ChainNode* next;  ///< The next node of the chain, or nullptr at the end.
  };

  /**
   * The hash table: an array of tableSize pointers, one per bucket. table[i] is
   * the first node of bucket i's chain, or nullptr if the bucket is empty.
   * Allocate with new ChainNode*[size]() (the () sets every pointer to nullptr)
   * and release with delete[].
   */
  ChainNode** table;
  int tableSize;
  int itemCount;
  double maxLoadFactor;

  /** @return the bucket number for a key: hashCode(key) % tableSize. */
  int getHashIndex(const KeyType& searchKey) const;

  /** Moves every entry into a bigger table of size nextPrime(2 * tableSize). */
  void rehash();
};

#include "hashed_map.cpp"

#endif  // HASHED_MAP_H_
