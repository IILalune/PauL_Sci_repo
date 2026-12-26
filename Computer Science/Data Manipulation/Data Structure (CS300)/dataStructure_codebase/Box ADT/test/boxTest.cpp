#include <gtest/gtest.h>
#include  "MagicBox.h"
#include "PlainBox.h"
#include "ToyBox.h"


TEST(PlainBoxTest, AddItems) {
    PlainBox<int> plainBox;

    plainBox.setItem(5);
    plainBox.setItem(8);

    EXPECT_EQ(plainBox.getItem(), 8);
}

TEST(MagicBoxTest, KeepFirstItem) {
    MagicBox<int> magicBox;

    magicBox.setItem(5);
    magicBox.setItem(8);

    EXPECT_EQ(magicBox.getItem(), 5);
}

TEST(ToyBoxTest, properToyStoring) {
    ToyBox<int> toyBox;

    toyBox.setItem(5);
    toyBox.setColor(WHITE);

    EXPECT_EQ(toyBox.getItem(), 5);
    EXPECT_EQ(toyBox.getColor(), WHITE);
}

