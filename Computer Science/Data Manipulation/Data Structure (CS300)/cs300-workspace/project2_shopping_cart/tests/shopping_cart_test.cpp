/**
 * @file shopping_cart_test.cpp
 * @brief Tests for the ResizeableArrayBag and ArrayShoppingCart classes.
 */

#include <gtest/gtest.h>

#include "ArrayShoppingCart.h"
#include "ResizeableArrayBag.h"

/** @brief Check that a new bag starts with no items. */
TEST(ResizeableArrayBagTest, StartsEmpty) {
    ResizeableArrayBag<int> bag;

    EXPECT_TRUE(bag.isEmpty());
    EXPECT_EQ(bag.getCurrentSize(), 0);
}

/** @brief Check that the bag resizes when more than seven items are added. */
TEST(ResizeableArrayBagTest, AddsMoreThanStartingCapacity) {
    ResizeableArrayBag<int> bag;

    for (int i = 0; i < 10; i++) {
        EXPECT_TRUE(bag.add(i));
    }

    EXPECT_EQ(bag.getCurrentSize(), 10);
    EXPECT_TRUE(bag.contains(9));
}

/** @brief Check that an item can be removed from the bag. */
TEST(ResizeableArrayBagTest, RemovesAnItem) {
    ResizeableArrayBag<int> bag;
    bag.add(10);
    bag.add(20);
    bag.add(30);

    EXPECT_TRUE(bag.remove(20));
    EXPECT_EQ(bag.getCurrentSize(), 2);
    EXPECT_FALSE(bag.contains(20));
    EXPECT_FALSE(bag.remove(99));
}

/** @brief Check that clear removes every item from the bag. */
TEST(ResizeableArrayBagTest, ClearsAllItems) {
    ResizeableArrayBag<int> bag;
    bag.add(10);
    bag.add(20);

    bag.clear();

    EXPECT_TRUE(bag.isEmpty());
    EXPECT_EQ(bag.getCurrentSize(), 0);
}

/** @brief Check that products are added and their prices are totaled. */
TEST(ArrayShoppingCartTest, AddsProductsAndCalculatesTotal) {
    ArrayShoppingCart cart;
    Product apple = {"Apple", 1.25};
    Product milk = {"Milk", 3.50};

    EXPECT_TRUE(cart.add(apple));
    EXPECT_TRUE(cart.add(milk));

    EXPECT_EQ(cart.getCurrentSize(), 2);
    EXPECT_DOUBLE_EQ(cart.totalCost(), 4.75);
}

/** @brief Check that the cart removes the requested product. */
TEST(ArrayShoppingCartTest, RemovesMatchingProduct) {
    ArrayShoppingCart cart;
    Product apple = {"Apple", 1.25};
    Product milk = {"Milk", 3.50};

    cart.add(apple);
    cart.add(milk);

    EXPECT_TRUE(cart.remove(apple));
    EXPECT_EQ(cart.getCurrentSize(), 1);
    EXPECT_DOUBLE_EQ(cart.totalCost(), 3.50);
    EXPECT_FALSE(cart.remove(apple));
}

/** @brief Check that clear empties the shopping cart. */
TEST(ArrayShoppingCartTest, ClearsTheCart) {
    ArrayShoppingCart cart;
    Product apple = {"Apple", 1.25};

    cart.add(apple);
    cart.clear();

    EXPECT_EQ(cart.getCurrentSize(), 0);
    EXPECT_TRUE(cart.getProducts().empty());
    EXPECT_DOUBLE_EQ(cart.totalCost(), 0.0);
}
