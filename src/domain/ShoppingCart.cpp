#include "domain/ShoppingCart.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <algorithm>

using namespace std;

void ShoppingCart::addItem(const CartItem& item){
    items.push_back(item);
}

int ShoppingCart::getSubtotalInCents() const {
    int64_t subtotal = 0;

    for(const CartItem& item : items){
        subtotal += item.getLineTotalInCents();
    }

    if(subtotal > numeric_limits<int>::max()){
        throw overflow_error("Cart subtotal is too large.");
    }
    return static_cast<int>(subtotal);
}

const vector<CartItem>& ShoppingCart::getItems() const{
    return items;
}

bool ShoppingCart::removeItemsByCode(const string& code){
    const auto oldSize = items.size();

    items.erase(
        remove_if(items.begin(), items.end(), 
        [&code](const CartItem& item){
            return item.getProduct().getProductCode() == code;   
        }),
        items.end()
    );
    return items.size() != oldSize;
}

void ShoppingCart::clear() {items.clear();}