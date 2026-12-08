#include <iostream>
#include <cstdint>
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
    SaleRepository sales(database);

    cout << "\n1 - New sale\n2 - Recent sales\n0 - Exit\nChoice: ";
    int choice = 0;
    if (!(cin >> choice)) {
        cerr << "Enter a valid choice.\n";
        return 1;
    }
    if (choice == 0) {
        return 0;
    }
    if (choice == 2) {
        const auto recent = sales.listRecent(10);
        if (recent.empty()) {
            cout << "No sales yet.\n";
        }
        for (const SaleSummary& sale : recent) {
            cout << "Sale #" << sale.saleId << " | "
                 << sale.createdAt << " | "
                 << sale.totalInCents << " cents\n";
        }

        cout << "Sale ID to view (0 to exit): ";
        int64_t requestedId = 0;
        if (!(cin >> requestedId) || requestedId < 0) {
            cerr << "Enter a valid sale ID.\n";
            return 1;
        }
        if (requestedId == 0) {
            return 0;
        }

        const auto details = sales.findById(requestedId);
        if (!details) {
            cout << "Sale not found.\n";
            return 0;
        }

        cout << "\nSale #" << details->saleId << '\n';
        for (const SavedSaleItem& item : details->items) {
            cout << item.productName << " | quantity " << item.quantity
                << " | weight " << item.weightMillipounds
                << " millipounds | " << item.lineTotalInCents << " cents\n";
        }
        cout << "Subtotal: " << details->subtotalInCents << " cents\n"
            << "Tax: " << details->taxInCents << " cents\n"
            << "Total: " << details->totalInCents << " cents\n"
            << "Cash: " << details->cashTenderedInCents << " cents\n"
            << "Change: " << details->changeInCents << " cents\n";

        return 0;
    }
    if (choice != 1) {
        cerr << "Unknown choice.\n";
        return 1;
    }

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
        cout << "Product code (c to change, r to remove, 0 to total): ";

        string code;
        if (!(cin >> code)) {
            cerr << "Could not read product code.\n";
            return 1;
        }
        if (code == "0") {
            break;
        }
        if(code == "r"){
            string codeToRemove;
            cout << "Product code to remove: " ;
            if(!(cin >> codeToRemove)){
                cerr << "Could not read product code.\n";
                return 1;
            }
            if (cart.removeItemsByCode(codeToRemove)){
                cout << "Removed product " << codeToRemove << ".\n";
            } else {
                cout << "That product is not in the cart.\n";
            }
            continue;
        }

        if (code == "c"){
            string codeToChange;
            cout << "Product code to change: ";
            if(!(cin >> codeToChange)){
                cerr << "Could not read product code.\n";
                return 1;
            }

            const Product* product = catalog.findByCode(codeToChange);
            bool inCart = false;
            for(const CartItem& item : cart.getItems()){
                if (item.getProduct().getProductCode() == codeToChange){
                    inCart = true;
                    break;
                }
            }

            if (product == nullptr || !inCart){
                cout << "That product is not in the cart.\n";
                continue;
            }

            const bool unit = product->getPricingType() == PricingType::UNIT;
            int amount = 0;
            cout << (unit ? "New quantity: "
                    : "New weight in thousanths of a pound: ");
            if (!(cin >> amount) || amount <= 0){
                cerr << "Enter a positive amount.\n";
                return 1;
            }

            CartItem updated(*product, unit ? amount : 0, unit ? 0 : amount);
            cart.removeItemsByCode(codeToChange);
            cart.addItem(updated);
            cout << "Updated " << product->getName() << ".\n";
            continue;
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
        const auto saleId = sales.save(cart, result);
        cout << "Sale #" << saleId << '\n';
        cout << ReceiptGenerator::generate(cart, result);
    } catch (const std::exception& error) {
        cerr << "Checkout failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}