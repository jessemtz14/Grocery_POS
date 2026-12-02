#include "domain/CartItem.hpp"
#include <cassert>
#include <stdexcept>

int main() {
    Product milk(1, "Milk", "1001", "Dairy", 349, PricingType::UNIT);
    Product bananas(2, "Bananas", "4011", "Produce", 59,
                    PricingType::WEIGHTED);

    assert(CartItem(milk, 2, 0).getLineTotalInCents() == 698);
    assert(CartItem(bananas, 0, 1500).getLineTotalInCents() == 89);

    try {
        CartItem invalid(milk, 0, 0);
        assert(false);
    } catch (const std::invalid_argument&) {
        // Expected.
    }
}