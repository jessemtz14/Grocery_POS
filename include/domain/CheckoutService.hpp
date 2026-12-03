#ifndef CHECKOUT_SERVICE_HPP
#define CHECKOUT_SERVICE_HPP

#include "domain/PricingEngine.hpp"

using namespace std;

struct CheckoutResult {
    int subtotalInCents;
    int taxInCents;
    int totalInCents;
    int cashTenderedInCents;
    int changeInCents;
};

class CheckoutService {
public: 
    explicit CheckoutService(const PricingEngine& pricingEngine);

    CheckoutResult completeCashSale(
        const ShoppingCart& cart,
        int cashTenderedInCents
    ) const;

private:
    const PricingEngine& pricingEngine;
};

#endif