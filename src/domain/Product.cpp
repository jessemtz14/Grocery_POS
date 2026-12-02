#include "domain/Product.hpp"
#include <stdexcept>

using namespace std;

// Initializes a product and validates its attributes
Product::Product(
    int productId, 
    const string& name, 
    const string& productCode,
    const string& category, 
    int priceInCents, 
    PricingType pricingType,
    bool active
) 
    : productId(productId),
      name(name), 
      productCode(productCode),
      category(category), 
      priceInCents(priceInCents), 
      pricingType(pricingType),
      active(active) 
    {
        // Ensure the product has a valid identifier.
        if (productId <= 0) {
            throw invalid_argument("Product ID must be positive.");
        }

        // Ensure required product information is provided.
        if (name.empty()) {
            throw invalid_argument("Product name cannot be empty.");
        }

        if (productCode.empty()) {
            throw invalid_argument("Product code cannot be empty.");
        }

        if (category.empty()) {
            throw invalid_argument("Product category cannot be empty.");
        }

        // Prevent invalid negative prices.
        if (priceInCents < 0) {
            throw invalid_argument("Product price cannot be negative.");
        }
    }

    const string& Product::getProductCode() const{
        return productCode;
    }
    
    const string& Product::getName() const {
        return name;
    }