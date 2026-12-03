#include "persistence/DatabaseManager.hpp"
#include <stdexcept>
#include <fstream>
#include <sstream>
using namespace std;

DatabaseManager::DatabaseManager(const string& path){
    if(sqlite3_open(path.c_str(), &connection) != SQLITE_OK){
        const string message = 
            connection ? sqlite3_errmsg(connection) : "Unknown SQLite error";
        sqlite3_close(connection);
        connection = nullptr;
        throw runtime_error("Could not open database: " + message);
    }

    if(sqlite3_exec(connection, "PRAGMA foreign_keys = ON;", 
                    nullptr, nullptr, nullptr) != SQLITE_OK) {
        const string message = sqlite3_errmsg(connection);
        sqlite3_close(connection);
        connection = nullptr;
        throw runtime_error("Could not enable foreign keys: " + message);
    }
}

DatabaseManager::~DatabaseManager() {
    sqlite3_close(connection);
}

sqlite3* DatabaseManager::get() const {
    return connection;
}

void DatabaseManager::initializeSchema(const string& schemaPath){
    ifstream file(schemaPath);
    if(!file){
        throw runtime_error("Could not open schema file: " + schemaPath);
    }

    ostringstream contents;
    contents << file.rdbuf();

    char *error = nullptr;
    const string sql = "BEGIN;\n" + contents.str() + "\nCOMMIT;";

    if(sqlite3_exec(connection, sql.c_str(), nullptr, nullptr, &error)
        != SQLITE_OK){
            const string message = error ? error : "Unknown SQLite error";
            sqlite3_free(error);
            sqlite3_exec(connection, "ROLLBACK;", nullptr, nullptr, nullptr);
            throw runtime_error("Could not initialize schema: " + message);
    }
}