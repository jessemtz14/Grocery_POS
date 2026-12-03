#include "domain/PricingEngine.hpp"
#include <cassert>

int main() {
    Product milk(1, "Milk", "1001", "Dairy",
                 349, PricingType::UNIT); // Not taxable
    Product soap(2, "Soap", "2001", "Household",
                 299, PricingType::UNIT, true, true); // Active, taxable

    ShoppingCart cart;
    cart.addItem(CartItem(milk, 2, 0));
    cart.addItem(CartItem(soap, 1, 0));

    PricingEngine pricing(825); // 8.25%
    assert(cart.getSubtotalInCents() == 997);
    assert(pricing.getTaxableSubtotalInCents(cart) == 299);
    assert(pricing.calculateTaxInCents(cart) == 25);
    assert(pricing.calculateTotalInCents(cart) == 1022);

    Product taxableSoap(20, "Soap", "SOAP20", "Household",
                    299, PricingType::UNIT, true, true);
    ShoppingCart twoSoapCart;
    twoSoapCart.addItem(CartItem(taxableSoap, 2, 0));

    PricingEngine perUnitPricing(825);
    assert(perUnitPricing.calculateTaxInCents(twoSoapCart) == 50);
    assert(perUnitPricing.calculateTotalInCents(twoSoapCart) == 648);
}