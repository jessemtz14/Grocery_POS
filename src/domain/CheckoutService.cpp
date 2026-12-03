#include "domain/CheckoutService.hpp"

#include <stdexcept>

CheckoutService::CheckoutService(const PricingEngine& pricingEngine)
    : pricingEngine(pricingEngine) {}

CheckoutResult CheckoutService::completeCashSale(
    const ShoppingCart& cart, 
    int cashTenderedInCents
) const {
    if(cart.getItems().empty()){
        throw invalid_argument("Cannot check out an empty cart.");
    }
    const int subtotal = cart.getSubtotalInCents();
    const int tax = pricingEngine.calculateTaxInCents(cart);
    const int total = pricingEngine.calculateTotalInCents(cart);

    if(cashTenderedInCents < total){
        throw  invalid_argument("Insufficient cash tendered.");
    }

    return {subtotal, tax, total, cashTenderedInCents, cashTenderedInCents - total};
}