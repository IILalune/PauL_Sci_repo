/**
 * @file HuffmanCoder.cpp
 * @brief Implementation of HuffmanCoder. Write the functions marked
 *        "ADD YOUR CODE HERE". The constructor is provided.
 */
#include "HuffmanCoder.h"

#include <stdexcept>

HuffmanCoder::HuffmanCoder(const std::string& text)
    : counts(countFrequencies(text)) {
  if (counts.empty()) {
    throw std::invalid_argument("HuffmanCoder: the text is empty");
  }
  rootPtr = buildTree(counts);
  codeTable = buildCodeTable(rootPtr);
}

void HuffmanCoder::insertInOrder(LinkedList<HuffmanNodePtr>& pending,
                                 const HuffmanNodePtr& node) {
  int newFrequency = node->getItem().frequency;

  for (int position = 1; position <= pending.getLength(); position++) {
    HuffmanNodePtr currentNode = pending.getEntry(position);
    int currentFrequency = currentNode->getItem().frequency;

    if (currentFrequency > newFrequency) {
      pending.insert(position, node);
      return;
    }
  }
  pending.insert(pending.getLength() + 1, node);
}

HuffmanNodePtr HuffmanCoder::buildTree(const std::vector<SymbolCount>& counts) {
  if (counts.empty()) {
    throw std::invalid_argument("buildTree: no counts");
  }

  LinkedList<HuffmanNodePtr> pending;
  for (const SymbolCount& count : counts) {
    HuffmanItem item = {count.symbol, count.count};
    HuffmanNodePtr node = std::make_shared<BinaryNode<HuffmanItem>>(item);
    insertInOrder(pending, node);
  }

  while (pending.getLength() > 1) {
    HuffmanNodePtr leftNode = pending.getEntry(1);
    pending.remove(1);
    HuffmanNodePtr rightNode = pending.getEntry(1);
    pending.remove(1);
    int newFrequency = leftNode->getItem().frequency + rightNode->getItem().frequency;
    HuffmanItem item = {'\0', newFrequency};
    HuffmanNodePtr parentNode =
        std::make_shared<BinaryNode<HuffmanItem>>(item);
    parentNode->setLeftChildPtr(leftNode);
    parentNode->setRightChildPtr(rightNode);
    insertInOrder(pending, parentNode);
  }
  return pending.getEntry(1);
}

std::map<char, std::string> HuffmanCoder::buildCodeTable(const HuffmanNodePtr& root) {
  std::map<char, std::string> table;
  collectCodes(root, "", table);
  return table;
}

void HuffmanCoder::collectCodes(const HuffmanNodePtr& node, const std::string& path,
                                std::map<char, std::string>& table) {
  if (node == nullptr) {
    return;
  }

  if (node->isLeaf()) {
    std::string code = path;
    if (code.empty()) {
      code = "0";
    }
    table[node->getItem().symbol] = code;
    return;
  }

  collectCodes(node->getLeftChildPtr(), path + "0", table);
  collectCodes(node->getRightChildPtr(), path + "1", table);
}

std::string HuffmanCoder::encode(const std::string& text) const {
  std::string bits;

  for (char symbol : text) {
    auto entry = codeTable.find(symbol);
    if (entry == codeTable.end()) {
      throw std::invalid_argument("encode: symbol has no code");
    }
    bits += entry->second;
  }
  return bits;
}

std::string HuffmanCoder::decode(const std::string& bits) const {
  std::string text;

  if (rootPtr->isLeaf()) {
    for (char bit : bits) {
      if (bit != '0') {
        throw std::invalid_argument("decode: invalid bit");
      }
      text += rootPtr->getItem().symbol;
    }
    return text;
  }

  HuffmanNodePtr currentNode = rootPtr;
  for (char bit : bits) {
    if (bit == '0') {
      currentNode = currentNode->getLeftChildPtr();
    } else if (bit == '1') {
      currentNode = currentNode->getRightChildPtr();
    } else {
      throw std::invalid_argument("decode: invalid bit");
    }
    
    if (currentNode == nullptr) {
      throw std::invalid_argument("decode: invalid code");
    }

    if (currentNode->isLeaf()) {
      text += currentNode->getItem().symbol;
      currentNode = rootPtr;
    }
  }
  if (currentNode != rootPtr) {
    throw std::invalid_argument("decode: incomplete code");
  }
  return text;
}

int HuffmanCoder::height(const HuffmanNodePtr& node) {
  if (node == nullptr) {
    return 0;
  }
  int leftHeight = height(node->getLeftChildPtr());
  int rightHeight = height(node->getRightChildPtr());
  if (leftHeight > rightHeight) {
    return leftHeight + 1;
  }
  return rightHeight + 1;
}

int HuffmanCoder::countLeaves(const HuffmanNodePtr& node) {
  if (node == nullptr) {
    return 0;
  }
  if (node->isLeaf()) {
    return 1;
  }
  return countLeaves(node->getLeftChildPtr()) +
         countLeaves(node->getRightChildPtr());
}

int HuffmanCoder::getHeight() const { return height(rootPtr); }

int HuffmanCoder::getNumberOfLeaves() const { return countLeaves(rootPtr); }
