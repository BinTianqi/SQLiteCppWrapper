module;

#include <optional>
#include <filesystem>
#include <sqlite3.h>

module SQLiteWrapper;

import :utils;

namespace SQLite {

Database::Database(const char* fileName) {
    auto ret = sqlite3_open(fileName, &_sqliteDb);
    checkOpenSuccess(ret);
}

Database::Database(const char16_t* fileName) {
    auto ret = sqlite3_open16(fileName, &_sqliteDb);
    checkOpenSuccess(ret);
}

Database::Database(const char* fileName, const int flags, const char *vfs) {
    auto ret = sqlite3_open_v2(fileName, &_sqliteDb, flags, vfs);
    checkOpenSuccess(ret);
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

Statement Database::prepare(const std::string_view sql, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare_v3(
        _sqliteDb, sql.data(), static_cast<int>(sql.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return Statement(stmt);
}

Statement Database::prepare(const std::u16string_view sql, const unsigned int flags) const {
    checkNotNull();
    sqlite3_stmt *stmt;
    const auto ret = sqlite3_prepare16_v3(
        _sqliteDb, sql.data(), static_cast<int>(sql.length()), flags, &stmt, nullptr
    );
    checkPrepareOk(ret);
    return Statement(stmt);
}

void Database::configure(int option, ...) {
    checkNotNull();
    va_list args;
    auto ret = sqlite3_db_config(_sqliteDb, option, args);
    Utils::checkError(ret, "Failed to configure database");
}

std::optional<std::string> Database::getName(int index) {
    checkNotNull();
    auto name = sqlite3_db_name(_sqliteDb, index);
    return Utils::getOptionalString(name);
}

bool Database::isReadOnly(const char* dbName) {
    checkNotNull();
    if (dbName == nullptr) throw Error("Database name required");
    int status = sqlite3_db_readonly(_sqliteDb, dbName);
    if (status == -1) {
        throw Error("Database doesn't exist on connection");
    }
    return status == 1;
}

bool Database::isReadOnly() {
    auto name = getName(0);
    return isReadOnly(name->c_str());
}

Status<int> Database::getStatus(int option, bool reset) {
    checkNotNull();
    auto result = Status<int>();
    auto ret = sqlite3_db_status(
        _sqliteDb, option, &result.value, &result.highwater, reset
    );
    Utils::checkError(ret, "Failed to retrieve database status");
    return result;
}

Status<int64_t> Database::getStatus64(int option, bool reset) {
    checkNotNull();
    sqlite3_int64 current, highest;
    auto ret = sqlite3_db_status64(_sqliteDb, option, &current, &highest, reset);
    auto result = Status<int64_t>(current, highest);
    Utils::checkError(ret, "Failed to retrieve database status");
    return result;
}

bool Database::getAutoCommit() {
    checkNotNull();
    return sqlite3_get_autocommit(_sqliteDb) != 0;
}

int Database::getErrorCode() {
    checkNotNull();
    return sqlite3_errcode(_sqliteDb);
}

int Database::getExtendedErrorCode() {
    checkNotNull();
    return sqlite3_extended_errcode(_sqliteDb);
}

std::optional<std::string> Database::getErrorMessage() {
    checkNotNull();
    auto msg = sqlite3_errmsg(_sqliteDb);
    return Utils::getOptionalString(msg);
}

std::optional<std::u16string> Database::getErrorMessage16() {
    checkNotNull();
    auto msg = sqlite3_errmsg16(_sqliteDb);
    return Utils::getOptionalString16(msg);
}

int Database::getErrorOffset() {
    checkNotNull();
    return sqlite3_error_offset(_sqliteDb);
}

void Database::flushCache() {
    checkNotNull();
    auto ret = sqlite3_db_cacheflush(_sqliteDb);
    Utils::checkError(ret, "Failed to flush cache");
}

Blob Database::openBlob(
    const char* db, const char* table, const char* column, int64_t row, int flags
) {
    auto handle = openBlobRaw(db, table, column, row, flags);
    return Blob(handle);
}

BlobStream Database::openBlobAsStream(
    const char* db, const char* table, const char* column, int64_t row, int flags
) {
    auto handle = openBlobRaw(db, table, column, row, flags);
    return BlobStream(handle);
}

sqlite3* Database::getSQLiteHandle() const {
    return _sqliteDb;
}

sqlite3_blob* Database::openBlobRaw(
    const char* db, const char* table, const char* column, int64_t row, int flags
) {
    checkNotNull();
    sqlite3_blob* result;
    auto ret = sqlite3_blob_open(_sqliteDb, db, table, column, row, flags, &result);
    Utils::checkError(ret, "Failed to open BLOB");
    return result;
}

void Database::checkOpenSuccess(int ret) {
    Utils::checkError(ret, "Failed to open database");
    checkNotNull();
}

void Database::checkNotNull() const {
    if (_sqliteDb == nullptr) {
        throw Error("Database handle is null");
    }
}

void Database::checkPrepareOk(const int ret) {
    Utils::checkError(ret, "Failed to prepare statement");
}

}
