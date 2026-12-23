module;

#include <format>
#include <string>
#include <string_view>
#include <sqlite3.h>

module SQLiteWrapper;

namespace SQLite {

Statement::Statement(sqlite3_stmt *s) {
    if (s == nullptr) {
        throw error("null stmt passed");
    }
    _sqliteStmt = s;
}

Statement::~Statement() {
    finalize();
}

int Statement::step() {
    checkNotFinalized();
    const auto ret = sqlite3_step(_sqliteStmt);
    if (ret != SQLITE_OK && ret != SQLITE_DONE && ret != SQLITE_ROW) {
        throw error("Failed to step statement", ret);
    }
    return ret;
}

void Statement::reset() {
    checkNotFinalized();
    const auto ret = sqlite3_reset(_sqliteStmt);
    if (ret != SQLITE_OK && ret != SQLITE_DONE && ret != SQLITE_ROW) {
        throw error("Failed to reset statement", ret);
    }
}

void Statement::finalize() {
    if (_sqliteStmt != nullptr) {
        sqlite3_finalize(_sqliteStmt);
        _sqliteStmt = nullptr;
    }
}

int Statement::getBindParamIndex(std::string_view name) const {
    checkNotFinalized();
    const auto index = sqlite3_bind_parameter_index(_sqliteStmt, name.data());
    if (index == 0) {
        throw error(std::format("Parameter {} not found", name));
    }
    return index;
}

void Statement::clearBindings() {
    checkNotFinalized();
    sqlite3_clear_bindings(_sqliteStmt);
}

void Statement::bindBlob(
    const int index, const void *data, const uint64_t size, const BindDestructor destructor
) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_blob64(_sqliteStmt, index, data, size, destructor);
    checkBindOk(ret);
}

void Statement::bindBlob(
    std::string_view param, const void *data, uint64_t size, BindDestructor destructor
) {
    bindBlob(getBindParamIndex(param), data, size, destructor);
}

void Statement::bindDouble(const int index, const double value) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_double(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindDouble(std::string_view param, double value) {
    bindDouble(getBindParamIndex(param), value);
}

void Statement::bindInt(const int index, const int value) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_int(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindInt(std::string_view param, int value) {
    bindInt(getBindParamIndex(param), value);
}

void Statement::bindInt64(const int index, const int64_t value) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_int64(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindInt64(std::string_view param, int64_t value) {
    bindInt64(getBindParamIndex(param), value);
}

void Statement::bindNull(const int index) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_null(_sqliteStmt, index);
    checkBindOk(ret);
}

void Statement::bindNull(std::string_view param) {
    bindNull(getBindParamIndex(param));
}

void Statement::bindText(
    const int index, const std::string_view text, const BindDestructor destructor
) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_text(_sqliteStmt, index, text.data(), static_cast<int>(text.length()), destructor);
    checkBindOk(ret);
}

void Statement::bindText(
    std::string_view param, std::string_view text, BindDestructor destructor
) {
    bindText(getBindParamIndex(param), text, destructor);
}

void Statement::bindText16(
    const int index, const std::u16string_view text, const BindDestructor destructor
) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_text16(_sqliteStmt, index, text.data(), static_cast<int>(text.length()), destructor);
    checkBindOk(ret);
}

void Statement::bindText16(
    std::string_view param, std::u16string_view text, BindDestructor destructor
) {
    bindText16(getBindParamIndex(param), text, destructor);
}

void Statement::bindText64(
    const int index, const std::string_view text, const BindDestructor destructor, const int encoding
) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_text64(
        _sqliteStmt, index, text.data(), text.length(), destructor, encoding
    );
    checkBindOk(ret);
}

void Statement::bindText64(
    std::string_view param, std::string_view text, BindDestructor destructor, int encoding
) {
    bindText64(getBindParamIndex(param), text, destructor, encoding);
}

void Statement::bindValue(const int index, const sqlite3_value *value) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_value(_sqliteStmt, index, value);
    checkBindOk(ret);
}

void Statement::bindValue(std::string_view param, const sqlite3_value *value) {
    bindValue(getBindParamIndex(param), value);
}

void Statement::bindPointer(
    const int index, void *pointer, const char *type, const BindDestructor destructor
) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_pointer(_sqliteStmt, index, pointer, type, destructor);
    checkBindOk(ret);
}

void Statement::bindPointer(
    std::string_view param, void *pointer, const char *type, BindDestructor destructor
) {
    bindPointer(getBindParamIndex(param), pointer, type, destructor);
}

void Statement::bindZeroBlob(const int index, const int size) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_zeroblob(_sqliteStmt, index, size);
    checkBindOk(ret);
}

void Statement::bindZeroBlob(std::string_view param, int size) {
    bindZeroBlob(getBindParamIndex(param), size);
}

void Statement::bindZeroBlob64(const int index, const uint64_t size) {
    checkNotFinalized();
    const auto ret = sqlite3_bind_zeroblob64(_sqliteStmt, index, size);
    checkBindOk(ret);
}

void Statement::bindZeroBlob64(std::string_view param, uint64_t size) {
    bindZeroBlob64(getBindParamIndex(param), size);
}

const void *Statement::getBlob(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_blob(_sqliteStmt, index);
}

double Statement::getDouble(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_double(_sqliteStmt, index);
}

int Statement::getInt(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_int(_sqliteStmt, index);
}

int64_t Statement::getInt64(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_int64(_sqliteStmt, index);
}

std::string_view Statement::getText(const int index) const {
    checkColumnIndex(index);
    return {
        reinterpret_cast<const char *>(sqlite3_column_text(_sqliteStmt, index)),
        static_cast<size_t>(sqlite3_column_bytes(_sqliteStmt, index))
    };
}

std::u16string_view Statement::getText16(const int index) const {
    checkColumnIndex(index);
    return {
        reinterpret_cast<const char16_t *>(sqlite3_column_text16(_sqliteStmt, index)),
        static_cast<size_t>(sqlite3_column_bytes16(_sqliteStmt, index)) / sizeof(char16_t)
    };
}

std::string Statement::getString(const int index) const {
    return std::string(getText(index));
}

std::u16string Statement::getU16string(const int index) const {
    return std::u16string(getText16(index));
}

sqlite3_value *Statement::getValue(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_value(_sqliteStmt, index);
}

int Statement::getBytes(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_bytes(_sqliteStmt, index);
}

int Statement::getBytes16(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_bytes16(_sqliteStmt, index);
}

int Statement::getType(const int index) const {
    checkColumnIndex(index);
    return sqlite3_column_type(_sqliteStmt, index);
}

int Statement::getColumnCount() const {
    checkNotFinalized();
    return sqlite3_column_count(_sqliteStmt);
}

int Statement::getDataCount() const {
    checkNotFinalized();
    return sqlite3_data_count(_sqliteStmt);
}

sqlite3_stmt *Statement::getSqliteStmt() const {
    return _sqliteStmt;
}

void Statement::checkNotFinalized() const {
    if (_sqliteStmt == nullptr) {
        throw error("Statement is already finalized");
    }
}

void Statement::checkBindOk(const int code) {
    if (code != SQLITE_OK) {
        throw error("Failed to bind parameter", code);
    }
}

void Statement::checkColumnIndex(const int index) const {
    checkNotFinalized();
    const auto count = sqlite3_column_count(_sqliteStmt);
    if (index >= count) {
        throw error("Column index out of range");
    }
}

}
