#include "domain/PricingEngine.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>

PricingEngine::PricingEngine(int taxRateBasisPoints)
    : taxRateBasisPoints(taxRateBasisPoints) {
        if (taxRateBasisPoints < 0 || taxRateBasisPoints > 1000){
            throw invalid_argument("Tax rate must be between 0% and 100%");
        }
}

int PricingEngine::getTaxableSubtotalInCents(const ShoppingCart& cart) const {
    int64_t subtotal = 0;

    for(const CartItem& item : cart.getItems()){
        if(item.getProduct().isTaxable()){
            subtotal += item.getLineTotalInCents();
        }
    }

    if (subtotal > numeric_limits<int>::max()){
        throw overflow_error("Taxable subtotal is too large.");
    }
    return static_cast<int>(subtotal);
}

int PricingEngine::calculateTaxInCents(const ShoppingCart& cart) const {
    const int64_t taxable = getTaxableSubtotalInCents(cart);
    return static_cast<int>(
        (taxable * taxRateBasisPoints + 5000) / 10000
    );
}

int PricingEngine::calculateTotalInCents(const ShoppingCart& cart) const{
    const int64_t total = 
        int64_t{cart.getSubtotalInCents()} + calculateTaxInCents(cart);

    if(total > numeric_limits<int>::max()){
        throw overflow_error("Transaction total is too large.");
    }
    return static_cast<int>(total);
}