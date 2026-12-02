#include "domain/ShoppingCart.hpp"
#include <cassert>

int main() {
    Product milk(1, "Milk", "1001", "Dairy", 349, PricingType::UNIT);
    Product bananas(2, "Bananas", "4011", "Produce", 59,
                    PricingType::WEIGHTED);

    ShoppingCart cart;
    assert(cart.getSubtotalInCents() == 0);

    cart.addItem(CartItem(milk, 2, 0));        // 698¢
    cart.addItem(CartItem(bananas, 0, 1500)); // 89¢

    assert(cart.getItems().size() == 2);
    assert(cart.getSubtotalInCents() == 787);

    assert(cart.removeItemsByCode("9999") == false);
    assert(cart.getItems().size() == 2);

    assert(cart.removeItemsByCode("4011") == true);
    assert(cart.getItems().size() == 1);
    assert(cart.getSubtotalInCents() == 698);

    cart.clear();
    assert(cart.getItems().empty());
    assert(cart.getSubtotalInCents() == 0);
}