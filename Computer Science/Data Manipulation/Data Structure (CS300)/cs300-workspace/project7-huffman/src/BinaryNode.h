/**
 * @file BinaryNode.h
 * @brief A node of a linked binary tree, as in Lecture 13 and the textbook.
 */
#ifndef BINARY_NODE_H_
#define BINARY_NODE_H_

#include <memory>

template <typename ItemType>
class BinaryNode {
 public:
  explicit BinaryNode(const ItemType& anItem)
      : item(anItem), leftChildPtr(nullptr), rightChildPtr(nullptr) {}

  ItemType getItem() const { return item; }
  void setItem(const ItemType& anItem) { item = anItem; }

  std::shared_ptr<BinaryNode<ItemType>> getLeftChildPtr() const {
    return leftChildPtr;
  }
  std::shared_ptr<BinaryNode<ItemType>> getRightChildPtr() const {
    return rightChildPtr;
  }
  void setLeftChildPtr(std::shared_ptr<BinaryNode<ItemType>> ptr) {
    leftChildPtr = ptr;
  }
  void setRightChildPtr(std::shared_ptr<BinaryNode<ItemType>> ptr) {
    rightChildPtr = ptr;
  }

  /** @return true if both child pointers are nullptr. */
  bool isLeaf() const {
    return leftChildPtr == nullptr && rightChildPtr == nullptr;
  }

 private:
  ItemType item;
  std::shared_ptr<BinaryNode<ItemType>> leftChildPtr;
  std::shared_ptr<BinaryNode<ItemType>> rightChildPtr;
};

#endif  // BINARY_NODE_H_
