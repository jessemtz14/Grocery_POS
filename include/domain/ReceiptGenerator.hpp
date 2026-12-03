#ifndef RECEIPT_GENERATOR_HPP
#define RECEIPT_GENERATOR_HPP

#include "domain/CheckoutService.hpp"
#include <string>
using namespace std;

class ReceiptGenerator {
public:
    static string generate(
        const ShoppingCart& cart,
        const CheckoutResult& result
    );
};

#endif