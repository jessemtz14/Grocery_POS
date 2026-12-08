#ifndef SALE_REPOSITORY_HPP
#define SALE_REPOSITORY_HPP

#include "domain/CheckoutService.hpp"
#include "persistence/DatabaseManager.hpp"
#include <cstdint>
#include <vector>
#include <string>
using namespace std;


struct SaleSummary{
    int64_t saleId;
    string createdAt;
    int totalInCents;
};

class SaleRepository {
public:
    explicit SaleRepository(DatabaseManager& database);
    int64_t save(
        const ShoppingCart& cart,
        const CheckoutResult& result
    );

    vector<SaleSummary> listRecent(int limit = 10) const;
private:
    DatabaseManager& database;
};

#endif