module;

#include <format>
#include <string>
#include <string_view>
#include <sqlite3.h>

module SQLiteWrapper;

import :utils;

namespace SQLite {

Statement::Statement(sqlite3_stmt *s) {
    if (s == nullptr) {
        throw Error("null stmt passed");
    }
    _sqliteStmt = s;
}

Statement::~Statement() {
    finalize();
}

int Statement::step() {
    checkStmtNotNull();
    const auto ret = sqlite3_step(_sqliteStmt);
    if (ret != SQLITE_OK && ret != SQLITE_DONE && ret != SQLITE_ROW) {
        throw Error("Failed to step statement", ret);
    }
    return ret;
}

void Statement::reset() {
    checkStmtNotNull();
    const auto ret = sqlite3_reset(_sqliteStmt);
    if (ret != SQLITE_OK && ret != SQLITE_DONE && ret != SQLITE_ROW) {
        throw Error("Failed to reset statement", ret);
    }
}

void Statement::finalize() {
    if (_sqliteStmt != nullptr) {
        sqlite3_finalize(_sqliteStmt);
        _sqliteStmt = nullptr;
    }
}

int Statement::getParamIndex(const char* name) {
    checkStmtNotNull();
    return sqlite3_bind_parameter_index(_sqliteStmt, name);
}

int Statement::getParamCount() {
    return sqlite3_bind_parameter_count(_sqliteStmt);
}

const char* Statement::getParamName(int index) {
    return sqlite3_bind_parameter_name(_sqliteStmt, index);
}

void Statement::clearBindings() {
    checkStmtNotNull();
    sqlite3_clear_bindings(_sqliteStmt);
}

// ======== BIND FUNCTIONS ========

void Statement::bindBlob(
    const int index, const void *data, const uint64_t size, const BindDestructor destructor
) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_blob64(_sqliteStmt, index, data, size, destructor);
    checkBindOk(ret);
}

void Statement::bindBlob(
    const char* param, const void *data, uint64_t size, BindDestructor destructor
) {
    bindBlob(getParamIndex(param), data, size, destructor);
}

void Statement::bindDouble(const int index, const double value) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_double(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindDouble(const char* param, double value) {
    bindDouble(getParamIndex(param), value);
}

void Statement::bindInt(const int index, const int value) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_int(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindInt(const char* param, int value) {
    bindInt(getParamIndex(param), value);
}

void Statement::bindInt64(const int index, const int64_t value) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_int64(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindInt64(const char* param, int64_t value) {
    bindInt64(getParamIndex(param), value);
}

void Statement::bindNull(const int index) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_null(_sqliteStmt, index);
    checkBindOk(ret);
}

void Statement::bindNull(const char* param) {
    bindNull(getParamIndex(param));
}

void Statement::bindText(
    const int index, const std::string_view text, const BindDestructor destructor
) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_text(_sqliteStmt, index, text.data(), static_cast<int>(text.length()), destructor);
    checkBindOk(ret);
}

void Statement::bindText(
    const char* param, std::string_view text, BindDestructor destructor
) {
    bindText(getParamIndex(param), text, destructor);
}

void Statement::bindText16(
    const int index, const std::u16string_view text, const BindDestructor destructor
) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_text16(_sqliteStmt, index, text.data(), static_cast<int>(text.length()), destructor);
    checkBindOk(ret);
}

void Statement::bindText16(
    const char* param, std::u16string_view text, BindDestructor destructor
) {
    bindText16(getParamIndex(param), text, destructor);
}

void Statement::bindText64(
    const int index, const std::string_view text, const BindDestructor destructor, const int encoding
) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_text64(
        _sqliteStmt, index, text.data(), text.length(), destructor, encoding
    );
    checkBindOk(ret);
}

void Statement::bindText64(
    const char* param, std::string_view text, BindDestructor destructor, int encoding
) {
    bindText64(getParamIndex(param), text, destructor, encoding);
}

void Statement::bindValue(const int index, const sqlite3_value *value) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_value(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindValue(const char* param, const sqlite3_value *value) {
    bindValue(getParamIndex(param), value);
}

void Statement::bindPointer(
    const int index, void *pointer, const char *type, const BindDestructor destructor
) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_pointer(_sqliteStmt, index, pointer, type, destructor);
    checkBindOk(ret);
}

void Statement::bindPointer(
    const char* param, void *pointer, const char *type, BindDestructor destructor
) {
    bindPointer(getParamIndex(param), pointer, type, destructor);
}

void Statement::bindZeroBlob(const int index, const int size) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_zeroblob(_sqliteStmt, index, size);
    checkBindOk(ret);
}

void Statement::bindZeroBlob(const char* param, int size) {
    bindZeroBlob(getParamIndex(param), size);
}

void Statement::bindZeroBlob64(const int index, const uint64_t size) {
    checkStmtNotNull();
    const auto ret = sqlite3_bind_zeroblob64(_sqliteStmt, index, size);
    checkBindOk(ret);
}

void Statement::bindZeroBlob64(const char* param, uint64_t size) {
    bindZeroBlob64(getParamIndex(param), size);
}

template<typename T>
void Statement::bindCarray(
    int index,
    std::span<T> data,
    int type,
    BindDestructor destructor,
    int flags
) {
    checkStmtNotNull();
    auto ret = sqlite3_carray_bind(
        _sqliteStmt, index, data.data(), data.size(), flags, destructor
    );
    checkBindOk(ret);
}

template<typename T>
void Statement::bindCarray(
    const char* param,
    std::span<T> data,
    int type,
    BindDestructor destructor,
    int flags
) {
    bindCarray(getParamIndex(param), data, type, destructor, flags);
}

template<typename T>
void Statement::bindCarrayV2(
    int index,
    std::span<T> data,
    int type,
    BindDestructor destructor,
    void* destructorParam,
    int flags
) {
    checkStmtNotNull();
    auto ret = sqlite3_carray_bind_v2(
        _sqliteStmt, index, data.data(), data.size(), flags, destructor, destructorParam
    );
    checkBindOk(ret);
}

template<typename T>
void Statement::bindCarrayV2(
    const char* param,
    std::span<T> data,
    int type,
    BindDestructor destructor,
    void* destructorParam,
    int flags
) {
    bindCarrayV2(getParamIndex(param), data, type, destructor, destructorParam, flags);
}

// ======== GET FUNCTIONS ========

const void *Statement::getBlob(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_blob(_sqliteStmt, index);
}

double Statement::getDouble(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_double(_sqliteStmt, index);
}

int Statement::getInt(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_int(_sqliteStmt, index);
}

int64_t Statement::getInt64(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_int64(_sqliteStmt, index);
}

std::string_view Statement::getText(const int index) {
    checkColumnIndex(index);
    return {
        reinterpret_cast<const char *>(sqlite3_column_text(_sqliteStmt, index)),
        static_cast<size_t>(sqlite3_column_bytes(_sqliteStmt, index))
    };
}

std::u16string_view Statement::getText16(const int index) {
    checkColumnIndex(index);
    return {
        reinterpret_cast<const char16_t *>(sqlite3_column_text16(_sqliteStmt, index)),
        static_cast<size_t>(sqlite3_column_bytes16(_sqliteStmt, index)) / sizeof(char16_t)
    };
}

std::string Statement::getString(const int index) {
    return std::string(getText(index));
}

std::u16string Statement::getU16string(const int index) {
    return std::u16string(getText16(index));
}

sqlite3_value *Statement::getValue(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_value(_sqliteStmt, index);
}

int Statement::getBytes(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_bytes(_sqliteStmt, index);
}

int Statement::getBytes16(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_bytes16(_sqliteStmt, index);
}

int Statement::getType(const int index) {
    checkColumnIndex(index);
    return sqlite3_column_type(_sqliteStmt, index);
}

// ======== END OF GET FUNCTIONS ========

int Statement::getColumnCount() {
    checkStmtNotNull();
    return sqlite3_column_count(_sqliteStmt);
}

int Statement::getDataCount() {
    checkStmtNotNull();
    return sqlite3_data_count(_sqliteStmt);
}

sqlite3_stmt* Statement::getSqliteStmt() const {
    return _sqliteStmt;
}

std::optional<std::string> Statement::getColumnDatabaseName(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_database_name(_sqliteStmt, index);
    return Utils::getOptionalString(name);
}

std::optional<std::u16string> Statement::getColumnDatabaseName16(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_database_name16(_sqliteStmt, index);
    return Utils::getOptionalString16(name);
}

std::optional<std::string> Statement::getColumnTableName(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_table_name(_sqliteStmt, index);
    return Utils::getOptionalString(name);
}

std::optional<std::u16string> Statement::getColumnTableName16(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_table_name16(_sqliteStmt, index);
    return Utils::getOptionalString16(name);
}

std::optional<std::string> Statement::getColumnOriginName(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_origin_name(_sqliteStmt, index);
    return Utils::getOptionalString(name);
}

std::optional<std::u16string> Statement::getColumnOriginName16(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_origin_name16(_sqliteStmt, index);
    return Utils::getOptionalString16(name);
}

std::optional<std::string> Statement::getColumnDeclType(int index) {
    checkColumnIndex(index);
    auto type = sqlite3_column_decltype(_sqliteStmt, index);
    return Utils::getOptionalString(type);
}

std::optional<std::string> Statement::getColumnName(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_name(_sqliteStmt, index);
    return Utils::getOptionalString(name);
}

std::optional<std::u16string> Statement::getColumnName16(int index) {
    checkColumnIndex(index);
    auto name = sqlite3_column_name16(_sqliteStmt, index);
    return Utils::getOptionalString16(name);
}

bool Statement::isBusy() {
    checkStmtNotNull();
    return sqlite3_stmt_busy(_sqliteStmt) != 0;
}

void Statement::setExplainMode(int mode) {
    checkStmtNotNull();
    auto ret = sqlite3_stmt_explain(_sqliteStmt, mode);
    checkError(ret, "Failed to set EXPLAIN mode");
}

int Statement::getExplainMode() {
    checkStmtNotNull();
    return sqlite3_stmt_isexplain(_sqliteStmt);
}

bool Statement::isReadOnly() {
    checkStmtNotNull();
    return sqlite3_stmt_readonly(_sqliteStmt) != 0;
}

int Statement::getStatus(int option, bool reset) {
    checkStmtNotNull();
    return sqlite3_stmt_status(_sqliteStmt, option, reset);
}

void Statement::checkStmtNotNull() {
    if (_sqliteStmt == nullptr) {
        throw Error("Statement is already finalized");
    }
}

void Statement::checkBindOk(const int code) {
    if (code != SQLITE_OK) {
        throw Error("Failed to bind parameter", code);
    }
}

void Statement::checkColumnIndex(const int index) {
    checkStmtNotNull();
    const auto count = sqlite3_column_count(_sqliteStmt);
    if (index >= count) {
        throw Error("Column index out of range");
    }
}

}
