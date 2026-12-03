#ifndef PRICING_ENGINE_HPP
#define PRICING_ENGINE_HPP

#include "domain/ShoppingCart.hpp"
using namespace std;

class PricingEngine {
public:
    // 100 basis points = 1%; 825 = 8.25%
    explicit PricingEngine(int taxRateBasisPoints);

    int getTaxableSubtotalInCents(const ShoppingCart& cart) const;
    int calculateTaxInCents(const ShoppingCart& cart) const;
    int calculateTotalInCents(const ShoppingCart& cart) const;

private:
    int taxRateBasisPoints;
};

#endif