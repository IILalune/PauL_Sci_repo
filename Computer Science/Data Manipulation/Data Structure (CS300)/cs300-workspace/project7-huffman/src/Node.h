/**
 * @file Node.h
 * @brief A node of a singly linked chain, from Lecture 10.
 */
#ifndef NODE_H_
#define NODE_H_

template <typename ItemType>
class Node {
 public:
  Node() : item(), next(nullptr) {}
  explicit Node(const ItemType& anItem) : item(anItem), next(nullptr) {}
  Node(const ItemType& anItem, Node<ItemType>* nextNodePtr)
      : item(anItem), next(nextNodePtr) {}

  void setItem(const ItemType& anItem) { item = anItem; }
  void setNext(Node<ItemType>* nextNodePtr) { next = nextNodePtr; }
  ItemType getItem() const { return item; }
  Node<ItemType>* getNext() const { return next; }

 private:
  ItemType item;
  Node<ItemType>* next;
};

#endif  // NODE_H_
