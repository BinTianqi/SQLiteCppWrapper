module;

#include <filesystem>
#include <sqlite3.h>

module SQLiteWrapper;

SQLiteDatabase::SQLiteDatabase(const std::filesystem::path &dbPath, const int flags, const char *vfs) {
    const auto ret = sqlite3_open_v2(dbPath.c_str(), &_sqliteDb, flags, vfs);
    if (ret != SQLITE_OK) {
        throw sqlite_error("Failed to open database", ret);
    }
    checkNotNull();
}

SQLiteDatabase::~SQLiteDatabase()  {
    close();
}

void SQLiteDatabase::close() {
    if (_sqliteDb != nullptr) {
        sqlite3_close_v2(_sqliteDb);
        _sqliteDb = nullptr;
    }
}

int SQLiteDatabase::execute(const std::string_view stmtText) const {
    auto stmt = prepare(stmtText);
    return stmt.step();
}

SQLiteStatement SQLiteDatabase::prepare(const std::string_view stmtText, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare_v3(
        _sqliteDb, stmtText.data(), static_cast<int>(stmtText.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return SQLiteStatement(stmt);
}

SQLiteStatement SQLiteDatabase::prepare16(const std::u16string_view stmtText, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare16_v3(
        _sqliteDb, stmtText.data(), static_cast<int>(stmtText.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return SQLiteStatement(stmt);
}

sqlite3 *SQLiteDatabase::getSqliteHandle() const {
    return _sqliteDb;
}

void SQLiteDatabase::checkNotNull() const {
    if (_sqliteDb == nullptr) {
        throw sqlite_error("Database handle is null");
    }
}

void SQLiteDatabase::checkPrepareOk(const int ret) {
    if (ret != SQLITE_OK) {
        throw sqlite_error("Failed to prepare statement", ret);
    }
}
