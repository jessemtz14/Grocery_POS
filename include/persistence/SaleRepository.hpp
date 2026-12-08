#ifndef SALE_REPOSITORY_HPP
#define SALE_REPOSITORY_HPP

#include "domain/CheckoutService.hpp"
#include "persistence/DatabaseManager.hpp"
#include <cstdint>
#include <vector>
#include <string>
#include <optional>

using namespace std;


struct SaleSummary{
    int64_t saleId;
    string createdAt;
    int totalInCents;
};

struct SavedSaleItem {
    string productName;
    int quantity;
    int weightMillipounds;
    int lineTotalInCents;
};

struct SaleDetails {
    int64_t saleId;
    string createdAt;
    int subtotalInCents;
    int taxInCents;
    int totalInCents;
    int cashTenderedInCents;
    int changeInCents;
    vector<SavedSaleItem> items;
};

class SaleRepository {
public:
    explicit SaleRepository(DatabaseManager& database);
    int64_t save(
        const ShoppingCart& cart,
        const CheckoutResult& result
    );

    vector<SaleSummary> listRecent(int limit = 10) const;
    std::optional<SaleDetails> findById(int64_t saleId) const;

private:
    DatabaseManager& database;
};

#endif