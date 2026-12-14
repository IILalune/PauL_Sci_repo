/**
 * @file ListInterface.h
 * @brief The List ADT from Lecture 10. Positions start at 1.
 */
#ifndef LIST_INTERFACE_H_
#define LIST_INTERFACE_H_

template <typename ItemType>
class ListInterface {
 public:
  virtual ~ListInterface() = default;

  /** @return true if the list has no entries. */
  virtual bool isEmpty() const = 0;

  /** @return the number of entries in the list. */
  virtual int getLength() const = 0;

  /**
   * @brief Inserts an entry at a position, shifting later entries back by one.
   * @param[in] newPosition A position from 1 to getLength() + 1.
   * @param[in] newEntry The entry to insert.
   * @return true if the position was valid and the entry was inserted.
   */
  virtual bool insert(int newPosition, const ItemType& newEntry) = 0;

  /**
   * @brief Removes the entry at a position, shifting later entries forward by one.
   * @param[in] position A position from 1 to getLength().
   * @return true if the position was valid and the entry was removed.
   */
  virtual bool remove(int position) = 0;

  /** @brief Removes all entries. */
  virtual void clear() = 0;

  /**
   * @param[in] position A position from 1 to getLength().
   * @return a copy of the entry at the position.
   * @throw std::out_of_range if the position is invalid.
   */
  virtual ItemType getEntry(int position) const = 0;

  /**
   * @brief Replaces the entry at a position.
   * @param[in] position A position from 1 to getLength().
   * @param[in] newEntry The replacement entry.
   * @return true if the position was valid and the entry was replaced.
   */
  virtual bool setEntry(int position, const ItemType& newEntry) = 0;
};

#endif  // LIST_INTERFACE_H_
