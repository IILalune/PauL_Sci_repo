#include <set>
#include <string>

#include <gtest/gtest.h>

#include "hash_code.h"

TEST(HashCodeTest, EmptyStringHasCodeZero) {
  EXPECT_EQ(hashCode(""), 0u);
}

TEST(HashCodeTest, OneCharacterHasItsCharacterCode) {
  EXPECT_EQ(hashCode("A"), 65u);  // 'A' is 65
}

TEST(HashCodeTest, BenHasTheExpectedCode) {
  // 66 * 31 + 101 = 2,147; 2,147 * 31 + 110 = 66,667
  EXPECT_EQ(hashCode("Ben"), 66667u);
}

TEST(HashCodeTest, ContactNamesHaveTheExpectedCodes) {
  EXPECT_EQ(hashCode("Ana"), 65972u);
  EXPECT_EQ(hashCode("Cam"), 67503u);
  EXPECT_EQ(hashCode("Dee"), 68580u);
  EXPECT_EQ(hashCode("Eli"), 69762u);
}

TEST(HashCodeTest, AnagramsGetDifferentCodes) {
  // Adding the character codes gives 454 for all four.
  EXPECT_EQ(hashCode("stop"), 3540994u);
  EXPECT_EQ(hashCode("pots"), 3446974u);
  std::set<std::size_t> codes = {hashCode("stop"), hashCode("pots"),
                                 hashCode("tops"), hashCode("spot")};
  EXPECT_EQ(codes.size(), 4u);
}

TEST(HashCodeTest, SameKeyAlwaysGivesSameCode) {
  EXPECT_EQ(hashCode("hash table"), hashCode(std::string("hash table")));
}

TEST(HashCodeTest, LongStringWrapsAroundOnOverflow) {
  // 31^22 is far larger than 2^64, so the total overflows size_t many times.
  // This value assumes a 64-bit size_t, as on current Windows and macOS builds.
  if (sizeof(std::size_t) == 8) {
    EXPECT_EQ(hashCode("separatechainingisfast"), 11276659205493678890ull);
  }
}
