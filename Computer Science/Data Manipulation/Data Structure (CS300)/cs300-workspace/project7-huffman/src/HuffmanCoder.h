/**
 * @file HuffmanCoder.h
 * @brief Huffman coding: builds a code tree from a text, then encodes and decodes.
 *
 * A Huffman code gives each character a string of bits, shorter for common
 * characters. The codes come from a binary tree whose leaves are the characters:
 * the code of a character is the path from the root to its leaf, where a step to
 * the left child is 0 and a step to the right child is 1.
 */
#ifndef HUFFMAN_CODER_H_
#define HUFFMAN_CODER_H_

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "BinaryNode.h"
#include "FrequencyCounter.h"
#include "LinkedList.h"

/** The item stored in every node of the code tree. */
struct HuffmanItem {
  char symbol;    ///< The character of a leaf; '\0' (unused) in an internal node.
  int frequency;  ///< For a leaf, its count; for an internal node, the sum of its children's.
};

using HuffmanNodePtr = std::shared_ptr<BinaryNode<HuffmanItem>>;

class HuffmanCoder {
 public:
  /**
   * @brief Counts the characters of a text, builds the code tree, and builds the
   *        code table. Provided: this calls the functions you write.
   * @param[in] text The text whose characters will be encoded.
   * @throw std::invalid_argument if the text is empty.
   */
  explicit HuffmanCoder(const std::string& text);

  /**
   * @brief Inserts a node into a list that is in order of frequency.
   *
   * The list is in non-decreasing order of frequency, lowest first. After the
   * call it still is. A node with the same frequency as nodes already in the list
   * goes AFTER all of them. The tie rule makes the codes the same for everyone.
   * Public so that the tests can call it directly.
   * @param[in,out] pending The list of nodes, in order of frequency.
   * @param[in] node The node to insert.
   * @pre node is not nullptr.
   */
  static void insertInOrder(LinkedList<HuffmanNodePtr>& pending,
                            const HuffmanNodePtr& node);

  /**
   * @brief Builds the Huffman tree for a list of counts.
   *
   * Put a leaf for each count in a list that is in order of frequency (use
   * insertInOrder). Then, until one node is left: remove the first two nodes,
   * make them the left child (the first removed) and the right child (the second
   * removed) of a new internal node whose frequency is the sum of theirs, and
   * insert the new node with insertInOrder. The one node left is the root.
   * Public so that the tests can call it directly.
   * @param[in] counts The counts, as countFrequencies() returns them.
   * @return the root of the tree. With one count, the root is a leaf.
   * @throw std::invalid_argument if counts is empty.
   */
  static HuffmanNodePtr buildTree(const std::vector<SymbolCount>& counts);

  /**
   * @brief Encodes a text.
   * @param[in] text A text made only of characters that were in the original text.
   * @return the codes of the characters of the text, joined as a string of '0'
   *         and '1' characters. The result is empty for an empty text.
   * @throw std::invalid_argument if a character has no code.
   */
  std::string encode(const std::string& text) const;

  /**
   * @brief Decodes a string of bits by walking the tree from the root: '0' moves
   *        to the left child, '1' to the right child, and a leaf ends one
   *        character, after which the walk starts again at the root.
   * @param[in] bits A string of '0' and '1' characters.
   * @return the decoded text. The result is empty for an empty string.
   * @throw std::invalid_argument if bits has a character other than '0' or '1',
   *        or if it ends in the middle of a code.
   */
  std::string decode(const std::string& bits) const;

  /** @return the height of the code tree: the number of levels. */
  int getHeight() const;

  /** @return the number of leaves of the code tree: the number of distinct characters. */
  int getNumberOfLeaves() const;

  /** @return the code of each character. Provided. */
  const std::map<char, std::string>& getCodeTable() const { return codeTable; }

  /** @return the counts, in order of increasing count. Provided. */
  const std::vector<SymbolCount>& getCounts() const { return counts; }

 private:
  /**
   * @brief Builds the code table for the tree rooted at root, by a recursive walk
   *        that carries the path from the root. If the root is a leaf (a text with
   *        one distinct character), that character's code is "0".
   * @return the table; empty if root is nullptr.
   */
  static std::map<char, std::string> buildCodeTable(const HuffmanNodePtr& root);

  /** The workhorse of buildCodeTable(): path is the code of the node so far. */
  static void collectCodes(const HuffmanNodePtr& node, const std::string& path,
                           std::map<char, std::string>& table);

  /** @return the number of levels of the tree rooted at node; 0 if nullptr. */
  static int height(const HuffmanNodePtr& node);

  /** @return the number of leaves of the tree rooted at node; 0 if nullptr. */
  static int countLeaves(const HuffmanNodePtr& node);

  std::vector<SymbolCount> counts;
  HuffmanNodePtr rootPtr;
  std::map<char, std::string> codeTable;
};

#endif  // HUFFMAN_CODER_H_
