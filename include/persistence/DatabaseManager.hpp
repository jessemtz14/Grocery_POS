#ifndef DATABASE_MANAGER_HPP
#define DATABASE_MANAGER_HPP

#include <sqlite3.h>
#include <string>
using namespace std;

class DatabaseManager {
public:
    explicit DatabaseManager(const string& path);
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    sqlite3* get() const;

    void initializeSchema(const string& schemaPath);
private:
    sqlite3* connection = nullptr;
};

#endif