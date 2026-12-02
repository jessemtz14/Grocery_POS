#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>
using namespace std;

enum class PricingType {
    UNIT,
    WEIGHTED
};

class Product {
public:
    Product(int productId, const string& name,
            const string& productCode, const string& category,
            int priceInCents, PricingType pricingType, bool active = true,
            bool taxable = false);

    int getProductId() const;
    const string& getName() const;
    const string& getProductCode() const;
    const string& getCategory() const;
    int getPriceInCents() const;
    PricingType getPricingType() const;
    bool isActive() const;
    bool isTaxable() const;

    void setName(const string& name);
    void setCategory(const string& category);
    void setPriceInCents(int priceInCents);
    void setActive(bool active);

private:
    int productId;
    string name;
    string productCode;
    string category;
    int priceInCents;
    PricingType pricingType;
    bool active;
    bool taxable;
};

#endif
