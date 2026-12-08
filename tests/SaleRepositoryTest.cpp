#include "persistence/SaleRepository.hpp"
#include <cassert>

int main(int argc, char* argv[]) {
    assert(argc == 2);

    DatabaseManager database(":memory:");
    database.initializeSchema(argv[1]);

    Product milk(1, "Milk", "1001", "Dairy", 349, PricingType::UNIT);
    ShoppingCart cart;
    cart.addItem(CartItem(milk, 2, 0));

    PricingEngine pricing(0);
    CheckoutService checkout(pricing);
    CheckoutResult result = checkout.completeCashSale(cart, 1000);

    SaleRepository repository(database);
    const auto saleId = repository.save(cart, result);
    assert(saleId > 0);

    sqlite3_stmt* statement = nullptr;
    assert(sqlite3_prepare_v2(
        database.get(),
        "SELECT product_name, line_total_cents FROM sale_items "
        "WHERE sale_id = ?;",
        -1, &statement, nullptr
    ) == SQLITE_OK);

    sqlite3_bind_int64(statement, 1, saleId);
    assert(sqlite3_step(statement) == SQLITE_ROW);
    assert(std::string(
        reinterpret_cast<const char*>(sqlite3_column_text(statement, 0))
    ) == "Milk");
    assert(sqlite3_column_int(statement, 1) == 698);
    assert(sqlite3_step(statement) == SQLITE_DONE);
    sqlite3_finalize(statement);

    const auto secondSaleId = repository.save(cart, result);
    const auto recent = repository.listRecent();

    assert(recent.size() == 2);
    assert(recent[0].saleId == secondSaleId); // Newest first
    assert(recent[1].saleId == saleId);
    assert(recent[0].totalInCents == 698);

    const auto oneSale = repository.listRecent(1);
    assert(oneSale.size() == 1);
    assert(oneSale[0].saleId == secondSaleId);

    const auto details = repository.findById(saleId);
    assert(details.has_value());
    assert(details->saleId == saleId);
    assert(details->subtotalInCents == 698);
    assert(details->totalInCents == 698);
    assert(details->cashTenderedInCents == 1000);
    assert(details->changeInCents == 302);
    assert(details->items.size() == 1);
    assert(details->items[0].productName == "Milk");
    assert(details->items[0].quantity == 2);
    assert(details->items[0].lineTotalInCents == 698);
    assert(!repository.findById(secondSaleId + 1).has_value());

}