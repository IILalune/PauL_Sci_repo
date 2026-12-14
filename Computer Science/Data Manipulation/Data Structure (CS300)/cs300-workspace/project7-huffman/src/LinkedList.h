/**
 * @file LinkedList.h
 * @brief The linked-chain List ADT from Lecture 10, with the Rule of 3.
 *
 * Provided complete. Positions start at 1. Walking to a position takes O(position)
 * time, so getEntry(), insert(), and remove() each cost O(position).
 */
#ifndef LINKED_LIST_H_
#define LINKED_LIST_H_

#include <stdexcept>

#include "ListInterface.h"
#include "Node.h"

template <typename ItemType>
class LinkedList : public ListInterface<ItemType> {
 public:
  LinkedList() : headPtr(nullptr), itemCount(0) {}

  /** @brief Deep copy: the new list has its own nodes. */
  LinkedList(const LinkedList<ItemType>& aList)
      : headPtr(nullptr), itemCount(0) {
    copyFrom(aList);
  }

  ~LinkedList() override { clear(); }

  LinkedList<ItemType>& operator=(const LinkedList<ItemType>& rhs) {
    if (this != &rhs) {
      clear();
      copyFrom(rhs);
    }
    return *this;
  }

  bool isEmpty() const override { return itemCount == 0; }

  int getLength() const override { return itemCount; }

  bool insert(int newPosition, const ItemType& newEntry) override {
    bool canInsert = (newPosition >= 1) && (newPosition <= itemCount + 1);
    if (!canInsert) {
      return false;
    }
    Node<ItemType>* newPtr = new Node<ItemType>(newEntry);
    if (newPosition == 1) {
      newPtr->setNext(headPtr);
      headPtr = newPtr;
    } else {
      Node<ItemType>* prevPtr = getNodeAt(newPosition - 1);
      newPtr->setNext(prevPtr->getNext());
      prevPtr->setNext(newPtr);
    }
    itemCount++;
    return true;
  }

  bool remove(int position) override {
    bool canRemove = (position >= 1) && (position <= itemCount);
    if (!canRemove) {
      return false;
    }
    Node<ItemType>* temp = nullptr;
    if (position == 1) {
      temp = headPtr;
      headPtr = headPtr->getNext();
    } else {
      Node<ItemType>* prevPtr = getNodeAt(position - 1);
      temp = prevPtr->getNext();
      prevPtr->setNext(temp->getNext());
    }
    temp->setNext(nullptr);
    delete temp;
    temp = nullptr;
    itemCount--;
    return true;
  }

  void clear() override {
    while (!isEmpty()) {
      remove(1);
    }
  }

  ItemType getEntry(int position) const override {
    if (position < 1 || position > itemCount) {
      throw std::out_of_range("LinkedList::getEntry(): invalid position");
    }
    return getNodeAt(position)->getItem();
  }

  bool setEntry(int position, const ItemType& newEntry) override {
    if (position < 1 || position > itemCount) {
      return false;
    }
    getNodeAt(position)->setItem(newEntry);
    return true;
  }

 private:
  Node<ItemType>* headPtr;
  int itemCount;

  /** @pre 1 <= position <= itemCount. */
  Node<ItemType>* getNodeAt(int position) const {
    Node<ItemType>* curPtr = headPtr;
    for (int skip = 1; skip < position; skip++) {
      curPtr = curPtr->getNext();
    }
    return curPtr;
  }

  void copyFrom(const LinkedList<ItemType>& aList) {
    Node<ItemType>* origPtr = aList.headPtr;
    Node<ItemType>* lastPtr = nullptr;
    while (origPtr != nullptr) {
      Node<ItemType>* newPtr = new Node<ItemType>(origPtr->getItem());
      if (lastPtr == nullptr) {
        headPtr = newPtr;
      } else {
        lastPtr->setNext(newPtr);
      }
      lastPtr = newPtr;
      origPtr = origPtr->getNext();
      itemCount++;
    }
  }
};

#endif  // LINKED_LIST_H_
