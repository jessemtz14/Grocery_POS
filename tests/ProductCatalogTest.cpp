#include "domain/ProductCatalog.hpp"
#include <cassert>
#include <stdexcept>

using namespace std;    

int main() {
    ProductCatalog catalog;
    catalog.addProduct(
        Product(1001, "Bananas", "4011", "Produce",
                59, PricingType::WEIGHTED
        )
    );
    
    assert(catalog.findByCode("4011") != nullptr);
    assert(catalog.findByCode("4011")->getName() == "Bananas");
    assert(catalog.findByCode("9999") == nullptr);
    
    try{
        catalog.addProduct(
            Product(
                1002, "Other bananas", "4011", "Produce",
                79, PricingType::WEIGHTED
            )
        );
        assert(false);
    } catch (const invalid_argument&){
        // expected.
    }


    return 0;
}