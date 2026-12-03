#include "domain/CheckoutService.hpp"
#include "domain/ReceiptGenerator.hpp"

#include <cassert>
#include <stdexcept>
#include <iostream>

int main() {
    Product milk(1, "Milk", "1001", "Dairy", 349, PricingType::UNIT);
    Product soap(2, "Soap", "2001", "Household",
                 299, PricingType::UNIT, true, true);

    ShoppingCart cart;
    cart.addItem(CartItem(milk, 2, 0));
    cart.addItem(CartItem(soap, 1, 0));

    PricingEngine pricing(825);
    CheckoutService checkout(pricing);

    CheckoutResult sale = checkout.completeCashSale(cart, 2000);
    assert(sale.subtotalInCents == 997);
    assert(sale.taxInCents == 25);
    assert(sale.totalInCents == 1022);
    assert(sale.changeInCents == 978);

    const std::string receipt = ReceiptGenerator::generate(cart, sale);
    std::cerr << receipt << '\n';
    assert(receipt.find("Milk  x2  $6.98") != std::string::npos);
    assert(receipt.find("Total:    $10.22") != std::string::npos);
    assert(receipt.find("Change:   $9.78") != std::string::npos);

    try {
        checkout.completeCashSale(cart, 1000);
        assert(false);
    } catch (const std::invalid_argument&) {
        // Expected: payment is insufficient.
    }

    ShoppingCart emptyCart;

    try {
        checkout.completeCashSale(emptyCart, 2000);
        assert(false);
    } catch (const std::invalid_argument&) {
        // Expected: an empty cart cannot be checked out.
    }

    return 0;
}