/** @file ShoppingCartInterface.h */
#ifndef SHOPPING_CART_INTERFACE_H_
#define SHOPPING_CART_INTERFACE_H_

#include <vector>
#include "Product.h"

class ShoppingCartInterface {
public:

    /**
        * @brief Add a product into the cart.
        * @param product The product to be added.
        * @return true if an item was removed.
        * 
    */
    virtual bool add(const Product& product) = 0;

     /**
        * @brief Remove a product from the cart.
        * @param product The product to be remove.
        * @return true if an item was removed.
        * 
    */
    virtual bool remove(const Product& product) = 0;
    
     /**
        * @brief Get the number of items in the cart.
        * @return the amount of products in the cart.
        * 
    */
    virtual int getCurrentSize() const = 0;

     /**
        * @brief Convert item in a bag into a vector.
        * @return a vector that contain the products currently in the cart.
        * 
    */
    virtual std::vector<Product> getProducts() const = 0;

     /**
        * @brief Calculate  the total amount of the items in the cart
        * @return the sum of all the the products in the bags.
        * 
    */
    virtual double totalCost() const = 0;
    
    /**
        * @brief Remove all product
        * @return an empty cart. 
        * 
    */
    virtual void clear() = 0;

    virtual ~ShoppingCartInterface() {}
};

#endif  // SHOPPING_CART_INTERFACE_H_
