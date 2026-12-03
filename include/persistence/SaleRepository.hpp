#ifndef SALE_REPOSITORY_HPP
#define SALE_REPOSITORY_HPP

#include "domain/CheckoutService.hpp"
#include "persistence/DatabaseManager.hpp"
#include <cstdint>

class SaleRepository {
public:
    explicit SaleRepository(DatabaseManager& database);
    int64_t save(
        const ShoppingCart& cart,
        const CheckoutResult& result
    );
private:
    DatabaseManager& database;
};

#endif