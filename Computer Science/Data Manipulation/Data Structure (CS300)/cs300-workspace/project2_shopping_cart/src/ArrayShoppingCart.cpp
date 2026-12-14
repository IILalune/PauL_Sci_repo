/** @file ArrayShoppingCart.cpp */

#include "ArrayShoppingCart.h"

bool ArrayShoppingCart::add(const Product& product) {
    return cartItems.add(product);
}

bool ArrayShoppingCart::remove(const Product& product) {
    std::vector<Product> products = cartItems.toVector();
    int productCount = products.size();

    for (int i = 0; i < productCount; i++) {
        if (products[i].name == product.name && products[i].price == product.price) {
            return cartItems.removeAt(i);
        }
    }

    return false;
}

int ArrayShoppingCart::getCurrentSize() const {
    return cartItems.getCurrentSize();
}

std::vector<Product> ArrayShoppingCart::getProducts() const {
    return cartItems.toVector();
}

double ArrayShoppingCart::totalCost() const {
    double total = 0.0;
    std::vector<Product> products = cartItems.toVector();
    int productCount = products.size();

    for (int i = 0; i < productCount; i++) {
        total += products[i].price;
    }

    return total;
}

void ArrayShoppingCart::clear() {
    cartItems.clear();
}
