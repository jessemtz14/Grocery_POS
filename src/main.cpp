#include <iostream>
#include "domain/ProductCatalog.hpp"
#include "persistence/DatabaseManager.hpp"
#include "domain/ReceiptGenerator.hpp"
#include "persistence/SaleRepository.hpp"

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


    DatabaseManager database("grocerpos.db");
    database.initializeSchema("data/schema.sql");
    cout << "Database ready." << endl;

    ProductCatalog catalog;
    catalog.addProduct(Product(1, "Milk", "1001", "Dairy",
                            349, PricingType::UNIT));
    catalog.addProduct(Product(2, "Soap", "2001", "Household",
                            299, PricingType::UNIT, true, true));

    catalog.addProduct(Product(3, "Bananas", "4011", "Produce",
                            59, PricingType::WEIGHTED));

    ShoppingCart cart;

    while (true) {
        cout << "\n1001 - Milk ($3.49)\n2001 - Soap ($2.99)\n4011 - Bananas ($0.59/lb)\n";
        cout << "Product code (0 to finish): ";

        string code;
        if (!(cin >> code)) {
            cerr << "Could not read product code.\n";
            return 1;
        }
        if (code == "0") {
            break;
        }

        const Product* selected = catalog.findByCode(code);
        if (selected == nullptr) {
            cout << "Product not found. Try again.\n";
            continue;
        }

        if (selected->getPricingType() == PricingType::UNIT) {
            int quantity = 0;
            cout << "Quantity: ";
            if (!(cin >> quantity) || quantity <= 0) {
                cerr << "Enter a positive quantity.\n";
                return 1;
            }
            cart.addItem(CartItem(*selected, quantity, 0));
        } else {
            int weight = 0;
            cout << "Weight in thousandths of a pound "
                        "(1500 = 1.5 lb): ";
            if (!(cin >> weight) || weight <= 0) {
                cerr << "Enter a positive weight.\n";
                return 1;
            }
            cart.addItem(CartItem(*selected, 0, weight));
        }

        cout << "Added " << selected->getName() << ".\n";

    }

    if (cart.getItems().empty()) {
        cout << "Sale cancelled.\n";
        return 0;
    }

    PricingEngine pricing(825);
    CheckoutService checkout(pricing);

    cout << "Subtotal: " << cart.getSubtotalInCents() << " cents\n";
    cout << "Tax: " << pricing.calculateTaxInCents(cart) << " cents\n";
    cout << "Total due: " << pricing.calculateTotalInCents(cart) << " cents\n";

    int cashCents = 0;
    cout << "Cash received, in cents: ";
    if (!(cin >> cashCents) || cashCents < 0) {
        cerr << "Enter a valid cash amount.\n";
        return 1;
    }

    try {
        CheckoutResult result = checkout.completeCashSale(cart, cashCents);
        SaleRepository sales(database);
        const auto saleId = sales.save(cart, result);
        cout << "Sale #" << saleId << '\n';
        cout << ReceiptGenerator::generate(cart, result);
    } catch (const std::exception& error) {
        cerr << "Checkout failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}