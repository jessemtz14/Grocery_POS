#include "domain/CartItem.hpp"
#include <stdexcept>
#include <cstdint>
#include <limits>

CartItem::CartItem(const Product& product, int quantity, int weightMillipounds)
    : product(product), quantity(quantity), weightMillipounds(weightMillipounds)
{
    if(product.getPricingType() == PricingType::UNIT){
        if(quantity <= 0 || weightMillipounds != 0){
            throw invalid_argument("Unit items need a positive quantity.");
        }
    } else {
        if(quantity != 0 || weightMillipounds <= 0){
            throw invalid_argument("Weighted items need zero quantity and a positive weight.");
        }
    }
}

const Product& CartItem::getProduct() const {return product;}
int CartItem::getQuantity() const {return quantity;}
int CartItem::getWeightMillipounds() const {return weightMillipounds;}

int CartItem::getLineTotalInCents() const {
    int64_t total;

    if(product.getPricingType() == PricingType::UNIT){
        total = int64_t{product.getPriceInCents()} * quantity;
    } else {
        // round the final weight price to the nearest cent
        total = (int64_t{product.getPriceInCents()} * 
                 weightMillipounds + 500) / 1000;
    }

    if(total > numeric_limits<int>::max()){
        throw overflow_error("Cart item total is too large.");
    }
    return static_cast<int>(total);
}