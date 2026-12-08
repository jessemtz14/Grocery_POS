#include "persistence/SaleRepository.hpp"

#include <stdexcept>
#include <string>
#include <optional>
#include <memory>

using namespace std;

namespace{
void runSql(sqlite3* db, const char* sql) {
    if(sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK){
        throw runtime_error(sqlite3_errmsg(db));
    }
}
}

SaleRepository::SaleRepository(DatabaseManager& database)
    : database(database) {}

int64_t SaleRepository::save(
    const ShoppingCart& cart,
    const CheckoutResult& result
) {
    if (cart.getItems().empty()){
        throw invalid_argument("Cannot save an empty sale.");
    }

    sqlite3* db = database.get();
    runSql(db, "BEGIN IMMEDIATE;");

    sqlite3_stmt* statement = nullptr;
    try {
        const char* saleSql = 
            "INSERT INTO sales "
            "(subtotal_cents, tax_cents, total_cents, "
            "cash_tendered_cents, change_cents) "
            "VALUES (?, ?, ?, ?, ?);";

        if (sqlite3_prepare_v2(db, saleSql, -1, &statement, nullptr)
            != SQLITE_OK) {
                throw runtime_error(sqlite3_errmsg(db));
        }

        sqlite3_bind_int(statement, 1, result.subtotalInCents);
        sqlite3_bind_int(statement, 2, result.taxInCents);
        sqlite3_bind_int(statement, 3, result.totalInCents);
        sqlite3_bind_int(statement, 4, result.cashTenderedInCents);
        sqlite3_bind_int(statement, 5, result.changeInCents);

        if(sqlite3_step(statement) != SQLITE_DONE){
            throw runtime_error(sqlite3_errmsg(db));
        }
        sqlite3_finalize(statement);
        statement = nullptr;

        const int64_t saleId = sqlite3_last_insert_rowid(db);

        const char* itemSql = 
            "INSERT INTO sale_items "
            "(sale_id, product_code, product_name, pricing_type, "
            "quantity, weight_millipounds, unit_price_cents, "
            "line_total_cents) VALUES(?, ?, ?, ?, ?, ?, ?, ?);";
        
        if(sqlite3_prepare_v2(db, itemSql, -1, &statement, nullptr)
            != SQLITE_OK){
                throw runtime_error(sqlite3_errmsg(db));
        }
        for (const CartItem& item : cart.getItems()) {
            sqlite3_reset(statement);
            sqlite3_clear_bindings(statement);

            const Product& product = item.getProduct();
            const char* type =
                product.getPricingType() == PricingType::UNIT
                    ? "UNIT" : "WEIGHTED";

            sqlite3_bind_int64(statement, 1, saleId);
            sqlite3_bind_text(statement, 2,
                product.getProductCode().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(statement, 3,
                product.getName().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(statement, 4, type, -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(statement, 5, item.getQuantity());
            sqlite3_bind_int(statement, 6, item.getWeightMillipounds());
            sqlite3_bind_int(statement, 7, product.getPriceInCents());
            sqlite3_bind_int(statement, 8, item.getLineTotalInCents());

            if (sqlite3_step(statement) != SQLITE_DONE) {
                throw std::runtime_error(sqlite3_errmsg(db));
            }
        }

        sqlite3_finalize(statement);
        statement = nullptr;
        runSql(db, "COMMIT;");
        return saleId;
    } catch (...) {
        sqlite3_finalize(statement);
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        throw;
    }
}

vector<SaleSummary> SaleRepository::listRecent(int limit) const {
    if (limit <= 0){
        throw invalid_argument("Limit must be positive.");
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql = 
        "SELECT sale_id, created_at, total_cents "
        "FROM sales ORDER BY sale_id DESC LIMIT ?;";

    sqlite3* db = database.get();
    if(sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK){
        throw runtime_error(sqlite3_errmsg(db));
    }
    sqlite3_bind_int(statement, 1, limit);
    vector<SaleSummary> sales;

    try {
        int status;
        while((status = sqlite3_step(statement)) == SQLITE_ROW) {
            sales.push_back({
                sqlite3_column_int64(statement, 0),
                reinterpret_cast<const char*>(
                    sqlite3_column_text(statement, 1)),
                sqlite3_column_int(statement,2)
            });
        }
        if(status != SQLITE_DONE){
            throw runtime_error(sqlite3_errmsg(db));
        }
    } catch (...) {
        sqlite3_finalize(statement);
        throw;
    }
    sqlite3_finalize(statement);
    return sales;
}

std::optional<SaleDetails> SaleRepository::findById(int64_t saleId) const {
    sqlite3* db = database.get();
    using Statement =
        unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

    auto prepare = [db](const char* sql) -> Statement {
        sqlite3_stmt* raw = nullptr;
        if (sqlite3_prepare_v2(db, sql, -1, &raw, nullptr) != SQLITE_OK){
            string message = sqlite3_errmsg(db);
            sqlite3_finalize (raw);
            throw runtime_error(message);
        }
        return Statement(raw, sqlite3_finalize);
    };

    auto sale = prepare(
        "SELECT sale_id, created_at, subtotal_cents, tax_cents, "
        "total_cents, cash_tendered_cents, change_cents "
        "FROM sales WHERE sale_id = ?;"
    );
    sqlite3_bind_int64(sale.get(), 1, saleId);

    int status = sqlite3_step(sale.get());

    if(status == SQLITE_DONE){
        return nullopt;
    }
    if (status != SQLITE_ROW){
        throw runtime_error(sqlite3_errmsg(db));
    }
    SaleDetails details{
        sqlite3_column_int64(sale.get(), 0),
        reinterpret_cast<const char*>(sqlite3_column_text(sale.get(), 1)),
        sqlite3_column_int(sale.get(), 2),
        sqlite3_column_int(sale.get(), 3),
        sqlite3_column_int(sale.get(), 4),
        sqlite3_column_int(sale.get(), 5),
        sqlite3_column_int(sale.get(), 6),
        {}
    };
    
    sale.reset();

    auto items = prepare(
        "SELECT product_name, quantity, weight_millipounds, "
        "line_total_cents FROM sale_items "
        "WHERE sale_id = ? ORDER BY item_id;");
    sqlite3_bind_int64(items.get(), 1, saleId);

    while ((status = sqlite3_step(items.get())) == SQLITE_ROW) {
        details.items.push_back({
            reinterpret_cast<const char*>(sqlite3_column_text(items.get(), 0)),
            sqlite3_column_int(items.get(), 1),
            sqlite3_column_int(items.get(), 2),
            sqlite3_column_int(items.get(), 3)
        });
    }
    if (status != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    return details;
}