#ifndef CART_ITEM_HPP
#define CART_ITEM_HPP

#include "domain/Product.hpp"

class CartItem {
public:
    CartItem(const Product& product, int quantity, int weightMillipounds);

    const Product& getProduct() const;
    int getQuantity() const;
    int getWeightMillipounds() const;
    int getLineTotalInCents() const;

private:
    Product product;
    int quantity; // Unit-priced products
    int weightMillipounds; // for weighted products, 1500 meand 1.5 lbs
};

#endif