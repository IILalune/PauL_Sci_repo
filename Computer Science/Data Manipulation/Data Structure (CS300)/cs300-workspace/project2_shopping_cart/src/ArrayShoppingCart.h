/** @file ArrayShoppingCart.h */

#ifndef ARRAY_SHOPPING_CART_H_
#define ARRAY_SHOPPING_CART_H_

#include "ResizeableArrayBag.h"
#include "ShoppingCartInterface.h"

class ArrayShoppingCart : public ShoppingCartInterface {
public:

    /**
     * @brief Add a product into the shopping cart.
     * @param product The product to add.
     * @return true if the product was added.
     */
    bool add(const Product& product);

    /**
     * @brief Remove a product from the shopping cart.
     * @param product The product to remove.
     * @return true if the product was removed.
     */
    bool remove(const Product& product);

    /**
     * @brief Get the number of products in the shopping cart.
     * @return The number of products currently in the cart.
     */
    int getCurrentSize() const;

    /**
     * @brief Put the products in the cart into a vector.
     * @return A vector containing the products in the cart.
     */
    std::vector<Product> getProducts() const;

    /**
     * @brief Calculate the total cost of the products in the cart.
     * @return The total price of all products in the cart.
     */
    double totalCost() const;

    /**
     * @brief Remove all products from the shopping cart.
     */
    void clear();

private:
    ResizeableArrayBag<Product> cartItems;
};

#endif  // ARRAY_SHOPPING_CART_H_
