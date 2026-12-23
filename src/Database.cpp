module;

#include <filesystem>
#include <sqlite3.h>

module SQLiteWrapper;

namespace SQLite {

Database::Database(const std::filesystem::path &dbPath, const int flags, const char *vfs) {
    const auto ret = sqlite3_open_v2(dbPath.c_str(), &_sqliteDb, flags, vfs);
    if (ret != SQLITE_OK) {
        throw Error("Failed to open database", ret);
    }
    checkNotNull();
}

Database::~Database()  {
    close();
}

void Database::close() {
    if (_sqliteDb != nullptr) {
        sqlite3_close_v2(_sqliteDb);
        _sqliteDb = nullptr;
    }
}

int Database::execute(const std::string_view stmtText) const {
    auto stmt = prepare(stmtText);
    return stmt.step();
}

Statement Database::prepare(const std::string_view stmtText, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare_v3(
        _sqliteDb, stmtText.data(), static_cast<int>(stmtText.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return Statement(stmt);
}

Statement Database::prepare16(const std::u16string_view stmtText, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare16_v3(
        _sqliteDb, stmtText.data(), static_cast<int>(stmtText.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return Statement(stmt);
}

sqlite3 *Database::getSqliteHandle() const {
    return _sqliteDb;
}

void Database::checkNotNull() const {
    if (_sqliteDb == nullptr) {
        throw Error("Database handle is null");
    }
}

void Database::checkPrepareOk(const int ret) {
    if (ret != SQLITE_OK) {
        throw Error("Failed to prepare statement", ret);
    }
}

}
