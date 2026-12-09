#include "persistence/ProductRepository.hpp"
#include <stdexcept>
#include <memory>

ProductRepository::ProductRepository(DatabaseManager& database)
    : database(database) {}

void ProductRepository::add(const Product& product) {
    sqlite3* db = database.get();
    sqlite3_stmt* statement = nullptr;

    const char* sql = 
        "INSERT INTO products "
        "(product_id, product_code, name, category, price_cents, "
        "pricing_type, active, taxable) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";
    
        if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) {
            throw runtime_error(sqlite3_errmsg(db));
        }

        const char* type = 
            product.getPricingType() == PricingType::UNIT ? "UNIT" : "WEIGHTED";

        sqlite3_bind_int(statement, 1, product.getProductId());
        sqlite3_bind_text(statement, 2, product.getProductCode().c_str(),
                          -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(statement, 3, product.getName().c_str(),
                            -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(statement, 4, product.getCategory().c_str(),
                            -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 5, product.getPriceInCents());
        sqlite3_bind_text(statement, 6, type, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 7, product.isActive() ? 1 : 0);
        sqlite3_bind_int(statement, 8, product.isTaxable() ? 1 : 0);

        if(sqlite3_step(statement) != SQLITE_DONE){
            const string message = sqlite3_errmsg(db);
            sqlite3_finalize(statement);
            throw runtime_error(message);
        }
        sqlite3_finalize(statement);
}

optional<Product> ProductRepository::findByCode(const string& code) const {
    sqlite3* db = database.get();
    sqlite3_stmt* raw = nullptr;

    const char* sql =
        "SELECT product_id, name, product_code, category, price_cents, "
        "pricing_type, active, taxable "
        "FROM products WHERE product_code = ?;";

    if (sqlite3_prepare_v2(db, sql, -1, &raw, nullptr) != SQLITE_OK) {
        throw runtime_error(sqlite3_errmsg(db));
    }
    unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>
        statement(raw, sqlite3_finalize);

    sqlite3_bind_text(statement.get(), 1, code.c_str(),
                      -1, SQLITE_TRANSIENT);

    const int status = sqlite3_step(statement.get());
    if (status == SQLITE_DONE) {
        return nullopt;
    }
    if (status != SQLITE_ROW) {
        throw runtime_error(sqlite3_errmsg(db));
    }

    const string type = reinterpret_cast<const char*>(
        sqlite3_column_text(statement.get(), 5));

    return Product(
        sqlite3_column_int(statement.get(), 0),
        reinterpret_cast<const char*>(sqlite3_column_text(statement.get(), 1)),
        reinterpret_cast<const char*>(sqlite3_column_text(statement.get(), 2)),
        reinterpret_cast<const char*>(sqlite3_column_text(statement.get(), 3)),
        sqlite3_column_int(statement.get(), 4),
        type == "UNIT" ? PricingType::UNIT : PricingType::WEIGHTED,
        sqlite3_column_int(statement.get(), 6) != 0,
        sqlite3_column_int(statement.get(), 7) != 0
    );
}