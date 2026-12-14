/**
 * @file test_coder.cpp
 * @brief Tests for HuffmanCoder::encode(), decode(), and the constructor.
 */
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "HuffmanCoder.h"

namespace {

TEST(CoderTest, EmptyTextThrows) {
  EXPECT_THROW(HuffmanCoder coder(""), std::invalid_argument);
}

TEST(CoderTest, EncodeABRACADABRA) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.encode("ABRACADABRA"), "01101110100010101101110");
}

TEST(CoderTest, EncodeAPartOfTheText) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.encode("CAB"), "1000110");
}

TEST(CoderTest, EncodeEmptyTextGivesEmptyBits) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.encode(""), "");
}

TEST(CoderTest, EncodeUnknownCharacterThrows) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_THROW(coder.encode("ABZ"), std::invalid_argument);
}

TEST(CoderTest, DecodeABRACADABRA) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.decode("01101110100010101101110"), "ABRACADABRA");
}

TEST(CoderTest, DecodeEmptyBitsGivesEmptyText) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_EQ(coder.decode(""), "");
}

TEST(CoderTest, DecodeBitsEndingInsideACodeThrows) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_THROW(coder.decode("011"), std::invalid_argument);  // "A", then "11" is not a full code
}

TEST(CoderTest, DecodeBadCharacterThrows) {
  HuffmanCoder coder("ABRACADABRA");
  EXPECT_THROW(coder.decode("01x1"), std::invalid_argument);
}

TEST(CoderTest, RoundTripOnAParagraph) {
  std::string text =
      "Every Thursday, the campus library holds a quiet study hour.\n"
      "Students bring laptops, notebooks, and a lot of coffee.";
  HuffmanCoder coder(text);
  EXPECT_EQ(coder.decode(coder.encode(text)), text);
}

TEST(CoderTest, EncodedTextIsShorterThanEightBitsPerCharacter) {
  std::string text = "aaaaaaaaaabbbbbcccd";
  HuffmanCoder coder(text);
  EXPECT_LT(coder.encode(text).size(), 8 * text.size());
}

TEST(CoderTest, OneSymbolTextUsesOneBitPerCharacter) {
  HuffmanCoder coder("zzzz");
  EXPECT_EQ(coder.encode("zzzz"), "0000");
  EXPECT_EQ(coder.decode("000"), "zzz");
}

TEST(CoderTest, OneSymbolTextRejectsABitOfOne) {
  HuffmanCoder coder("zzzz");
  EXPECT_THROW(coder.decode("01"), std::invalid_argument);
}

TEST(StudentCoderTest, EqualCountsRoundTrip) {
  HuffmanCoder coder("abcd");
  EXPECT_EQ(coder.decode(coder.encode("dcba")), "dcba");
}

TEST(StudentCoderTest, DecodePartialCodeThrows) {
  HuffmanCoder coder("aabbbbcc");
  EXPECT_THROW(coder.decode("1"), std::invalid_argument);
}

}  // namespace
