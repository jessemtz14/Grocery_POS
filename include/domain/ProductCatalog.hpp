#ifndef PRODUCT_CATALOG_HPP
#define PRODUCT_CATALOG_HPP

#include "domain/Product.hpp"
#include <string>
#include <unordered_map>

using namespace std;

class ProductCatalog{
public:
    void addProduct(const Product& product);
    const Product* findByCode(const string& code) const;

private:
    unordered_map<string, Product> productsByCode;

};


#endif