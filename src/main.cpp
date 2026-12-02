#include <iostream>
#include "domain/ProductCatalog.hpp"

using namespace std;

int main(){
    // Display the application startup banner.
    cout << "================================\n";
    cout << "           GrocerPOS\n";
    cout << "   Grocery Point-of-Sale System\n";
    cout << "         Version 1.0.0\n";
    cout << "================================\n";

    // Confirm that the application initialized successfully.
    cout << "System initialized successfully." << endl;

    ProductCatalog catalog;
    catalog.addProduct(Product(1001, "Bananas", "4011", "Produce",
                        59, PricingType::WEIGHTED));

    const Product* found = catalog.findByCode("4011");
    cout << "Found: " << found->getName() << endl;
    cout << "Missing code: " << (catalog.findByCode("9999") == nullptr) << endl;



    return 0;
}