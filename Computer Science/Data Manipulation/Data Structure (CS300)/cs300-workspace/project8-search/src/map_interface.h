/**
 * @file map_interface.h
 * @brief The Map ADT.
 */
#ifndef MAP_INTERFACE_H_
#define MAP_INTERFACE_H_

/**
 * The Map ADT: items found by search key, with distinct keys.
 *
 * @tparam ItemType the type of the items
 * @tparam KeyType the type of the search keys (item type first, then key type)
 */
template <typename ItemType, typename KeyType>
class MapInterface {
 public:
  virtual ~MapInterface() = default;

  /** @return true if the map has no items. */
  virtual bool isEmpty() const = 0;

  /** @return the number of items in the map. */
  virtual int getNumberOfItems() const = 0;

  /**
   * Adds an item with a search key, if the key is not already in the map.
   *
   * @return true if the item was added, false if the key was already present
   *     (the map is unchanged)
   */
  virtual bool add(const KeyType& searchKey, const ItemType& newItem) = 0;

  /** @return true if the item with searchKey was removed, false if no such key. */
  virtual bool remove(const KeyType& searchKey) = 0;

  /** Removes all items. */
  virtual void clear() = 0;

  /**
   * @return a copy of the item with searchKey
   * @throw std::out_of_range if searchKey is not in the map
   */
  virtual ItemType getItem(const KeyType& searchKey) const = 0;

  /** @return true if the map has an item with searchKey. */
  virtual bool contains(const KeyType& searchKey) const = 0;

  /** Calls visit() on every item, in no particular order. */
  virtual void traverse(void visit(ItemType&)) const = 0;
};

#endif  // MAP_INTERFACE_H_
