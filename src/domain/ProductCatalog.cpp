#include "domain/ProductCatalog.hpp"
#include <stdexcept>
using namespace std;

void ProductCatalog::addProduct(const Product& product){
    auto result = productsByCode.emplace(product.getProductCode(), product);

    if(!result.second){
        throw invalid_argument("Product code already exists.");
    }
}

const Product* ProductCatalog::findByCode(const string& code) const {
    auto it = productsByCode.find(code);

    if(it == productsByCode.end()){
        return nullptr;
    }

    return &it->second;
}