#include "persistence/DatabaseManager.hpp"
#include <cassert>

int main() {
    DatabaseManager database(":memory:");
    assert(database.get() != nullptr);

    sqlite3_stmt* statement = nullptr;
    assert(sqlite3_prepare_v2(database.get(), "PRAGMA foreign_keys;",
                              -1, &statement, nullptr) == SQLITE_OK);
    assert(sqlite3_step(statement) == SQLITE_ROW);
    assert(sqlite3_column_int(statement, 0) == 1);
    sqlite3_finalize(statement);
}