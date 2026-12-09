#ifndef PRODUCT_REPOSITORY_HPP
#define PRODUCT_REPOSITORY_HPP

#include "domain/Product.hpp"
#include "persistence/DatabaseManager.hpp"
#include <optional>
#include <string>
#include <vector>
using namespace std;

class ProductRepository {
public:
    explicit ProductRepository(DatabaseManager& database);

    void add(const Product& product);
    optional<Product> findByCode(const string& code) const;
    vector<Product> listActive() const;

private:
    DatabaseManager& database;

};

#endif