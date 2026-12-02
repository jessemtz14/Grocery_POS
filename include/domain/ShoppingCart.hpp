#ifndef SHOPPING_CART_HPP
#define SHOPPING_CART_HPP

#include "domain/CartItem.hpp"
#include <vector>

class ShoppingCart {
public:
    void addItem(const CartItem& item);
    int getSubtotalInCents() const;
    const vector<CartItem>& getItems() const;
    bool removeItemsByCode(const string& code);
    void clear();

private:
    vector<CartItem> items;
};


#endif