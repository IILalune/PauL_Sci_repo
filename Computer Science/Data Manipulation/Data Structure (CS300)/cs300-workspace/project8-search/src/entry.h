/**
 * @file entry.h
 * @brief A search key and its item, as stored in a Map.
 */
#ifndef ENTRY_H_
#define ENTRY_H_

/**
 * A search key and its item, as stored in a Map.
 */
template <typename ItemType, typename KeyType>
class Entry {
 public:
  Entry(const KeyType& searchKey, const ItemType& newItem)
      : key(searchKey), item(newItem) {}

  KeyType getKey() const { return key; }

  /** @return a copy of the item. */
  ItemType getItem() const { return item; }

  void setItem(const ItemType& newItem) { item = newItem; }

  /** @return a pointer to the item stored in this entry (not a copy). */
  ItemType* getItemPtr() { return &item; }

 private:
  KeyType key;
  ItemType item;
};

#endif  // ENTRY_H_
