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
    bool active,
    bool taxable
) 
    : productId(productId),
      name(name), 
      productCode(productCode),
      category(category), 
      priceInCents(priceInCents), 
      pricingType(pricingType),
      active(active),
      taxable(taxable)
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

    // Getters
    const string& Product::getProductCode() const{return productCode;}
    const string& Product::getName() const {return name;}
    int Product::getProductId() const {return productId;}
    const string& Product::getCategory() const {return category;}
    int Product::getPriceInCents() const { return priceInCents;}
    PricingType Product::getPricingType() const {return pricingType;}
    bool Product::isActive() const {return active;}
    bool Product::isTaxable() const {return taxable;}

    // Setters
    void Product::setName(const string& value){
        if(value.empty()){
            throw invalid_argument("Product name cannot be empty.");
        }
        name = value;
    }

    void Product::setCategory(const string& value){
        if(value.empty()){
            throw invalid_argument("Product category cannot be empty.");
        }
        category = value;
    }

    void Product::setPriceInCents(int value){
        if(value < 0){
            throw invalid_argument("Product price cannot be negative.");
        }
        priceInCents = value;
    }

    void Product::setActive(bool value) {active = value;}
