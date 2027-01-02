module;

#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <sqlite3.h>

export module SQLiteWrapper:statement;

import :constants;

namespace SQLite {

/**
 * Wrapper of `sqlite3_stmt`
 */
export class Statement {
public:
    /**
     * Use SQLite::Database::prepare() to prepare a statement
     */
    explicit Statement(sqlite3_stmt *s);

    Statement(Statement&) = delete("Copying a SQLite::Statement is not allowed");

    ~Statement();

    /**
     * Wrapper of `sqlite3_step()`
     *
     * @throws SQLite::Error if the returned value is neither `SQLITE_DONE` nor `SQLITE_ROW`
     */
    int step();

    /**
     * Wrapper of `sqlite3_reset()`
     *
     * @throws SQLite::Error
     */
    void reset();

    /**
     * Wrapper of `sqlite3_bind_parameter_index()`
     */
    [[nodiscard]] int getParamIndex(const char* name);

    /**
     * Wrapper of `sqlite_bind_parameter_count()`
     */
    [[nodiscard]] int getParamCount();

    /**
     * Wrapper of `sqlite_bind_parameter_name()`
     *
     * @returns Parameter name, maybe `nullptr`.
     */
    [[nodiscard]] const char* getParamName(int index);

    /**
     * Wrapper of `sqlite3_clear_bindings()`
     */
    void clearBindings();

    // ======== BIND FUNCTIONS ========

    /**
     * Wrapper of `sqlite3_bind_blob64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindBlob(int index, const void *data, uint64_t size, BindDestructor destructor);

    /**
     * Wrapper of `sqlite3_bind_blob64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    template<typename T>
    void bindBlob(int index, std::span<T> data, BindDestructor destructor = STATIC) {
        bindBlob(index, data.data(), data.size_bytes(), destructor);
    }

    /**
     * Wrapper of `sqlite3_bind_blob64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindBlob(const char* param, const void *data, uint64_t size, BindDestructor destructor);

    /**
     * Wrapper of `sqlite3_bind_blob64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    template<typename T>
    void bindBlob(
        const char* param, std::span<T> data, BindDestructor destructor = STATIC
    ) {
        bindBlob(param, data.data(), data.size_bytes(), destructor);
    }

    /**
     * Wrapper of `sqlite3_bind_double()`
     */
    void bindDouble(int index, double value);

    /** 
     * Wrapper of `sqlite3_bind_double()`
     */
    void bindDouble(const char* param, double value);

    /**
     * Wrapper of `sqlite3_bind_int()`
     */
    void bindInt(int index, int value);

    /** 
     * Wrapper of `sqlite3_bind_int()`
     */
    void bindInt(const char* param, int value);

    /**
     * Wrapper of `sqlite3_bind_int64()`
     */
    void bindInt64(int index, int64_t value);

    /** 
     * Wrapper of `sqlite3_bind_int64()`
     */
    void bindInt64(const char* param, int64_t value);

    /**
     * Wrapper of `sqlite3_bind_null()`
     */
    void bindNull(int index);

    /** 
     * Wrapper of `sqlite3_bind_null()`
     */
    void bindNull(const char* param);

    /**
     * Wrapper of `sqlite3_bind_text()`
     *
     * @param destructor default to `SQLite::STATIC`, in which case `text` must remain valid
     *   until either the prepared statement is finalized or the same SQL parameter is bound to something else. \n
     *   If `SQLite::TRANSIENT` is passed, SQLite will create an internal copy and manage its lifecycle. \n
     *   A custom destructor can also be passed.
     */
    void bindText(int index, std::string_view text, BindDestructor destructor = STATIC);

    /** 
     * Wrapper of `sqlite3_bind_text()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindText(const char* param, std::string_view text, BindDestructor destructor = STATIC);

    /**
     * Wrapper of `sqlite3_bind_text16()`
     */
    void bindText16(int index, std::u16string_view text, BindDestructor destructor = STATIC);

    /** 
     * Wrapper of `sqlite3_bind_text16()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindText16(const char* param, std::u16string_view text, BindDestructor destructor = STATIC);

    /**
     * Wrapper of `sqlite3_bind_text64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindText64(int index, std::string_view text, BindDestructor destructor, int encoding);

    /** 
     * Wrapper of `sqlite3_bind_text64()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindText64(const char* param, std::string_view text, BindDestructor destructor, int encoding);

    /**
     * Wrapper of `sqlite3_bind_value()`
     */
    void bindValue(int index, const sqlite3_value *value);

    /** 
     * Wrapper of `sqlite3_bind_value()`
     */
    void bindValue(const char* param, const sqlite3_value *value);

    /**
     * Wrapper of `sqlite3_bind_pointer()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindPointer(int index, void *pointer, const char *type, BindDestructor destructor = STATIC);

    /** 
     * Wrapper of `sqlite3_bind_pointer()`
     *
     * @see bindText(int, std::string_view, BindDestructor)
     */
    void bindPointer(
        const char* param, void *pointer, const char *type, BindDestructor destructor = STATIC
    );

    /**
     * Wrapper of `sqlite3_bind_zeroblob()`
     */
    void bindZeroBlob(int index, int size);

    /** 
     * Wrapper of `sqlite3_bind_zeroblob()`
     */
    void bindZeroBlob(const char* param, int size);

    /**
     * Wrapper of `sqlite3_bind_zeroblob64()`
     */
    void bindZeroBlob64(int index, uint64_t size);

    /** 
     * Wrapper of `sqlite3_bind_zeroblob64()`
     */
    void bindZeroBlob64(const char* param, uint64_t size);

    /**
     * Wrapper of `sqlite3_carray_bind()`
     */
    template<typename T>
    void bindCarray(
        int index,
        std::span<T> data,
        int type,
        BindDestructor destructor = STATIC,
        int flags = 0
    );

    /**
     * Wrapper of `sqlite3_carray_bind()`
     */
    template<typename T>
    void bindCarray(
        const char* param,
        std::span<T> data,
        int type,
        BindDestructor destructor = STATIC,
        int flags = 0
    );

    /**
     * Wrapper of `sqlite3_carray_bind_v2()`
     */
    template<typename T>
    void bindCarrayV2(
        int index,
        std::span<T> data,
        int type,
        BindDestructor destructor,
        void* destructorParam,
        int flags = 0
    );

    /**
     * Wrapper of `sqlite3_carray_bind_v2()`
     */
    template<typename T>
    void bindCarrayV2(
        const char* param,
        std::span<T> data,
        int type,
        BindDestructor destructor,
        void* destructorParam,
        int flags = 0
    );

    // ======== GET FUNCTIONS ========

    /**
     * Wrapper of `sqlite3_column_blob()`
     *
     * @tparam T any 1-byte type, such as `uint8_t`, `char`, `std::byte`.
     * @throws SQLite::Error if column index out of range
     */
    template<typename T> requires (sizeof(T) == 1)
    [[nodiscard]] std::span<const T> getBlob(int index) {
        checkColumnIndex(index);
        auto ptr = sqlite3_column_blob(_sqliteStmt, index);
        auto size = sqlite3_column_bytes(_sqliteStmt, index);
        return {
            static_cast<const T*>(ptr),
            static_cast<size_t>(size)
        };
    }

    /**
     * Wrapper of `sqlite3_column_double()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] double getDouble(int index);

    /**
     * Wrapper of `sqlite3_column_int()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] int getInt(int index);

    /**
     * Wrapper of `sqlite3_column_int64()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] int64_t getInt64(int index);

    /**
     * Wrapper of `sqlite3_column_text()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] std::string_view getText(int index);

    /**
     * Wrapper of `sqlite3_column_text16()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] std::u16string_view getText16(int index);
    /**
     * Wrapper of `sqlite3_column_text()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] std::string getString(int index);

    /**
     * Wrapper of `sqlite3_column_text16()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] std::u16string getU16string(int index);

    /**
     * Wrapper of `sqlite3_column_value()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] sqlite3_value *getValue(int index);

    /**
     * Wrapper of `sqlite3_column_bytes()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] int getBytes(int index);

    /**
     * Wrapper of `sqlite3_column_bytes16()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] int getBytes16(int index);

    /**
     * Wrapper of `sqlite3_column_type()`
     *
     * @throws SQLite::Error if column index out of range
     */
    [[nodiscard]] int getType(int index);

    // ======== END OF GET FUNCTIONS ========

    /**
     * Wrapper of `sqlite3_column_count()`
     */
    [[nodiscard]] int getColumnCount();

    /**
     * Wrapper of `sqlite3_data_count()`
     */
    [[nodiscard]] int getDataCount();

    /**
     * Gets the internal `sqlite3_stmt` handle
     */
    [[nodiscard]] sqlite3_stmt* getSqliteStmt() const;

#ifdef SQLITE_WRAPPER_COLUMN_METADATA
    /**
     * Wrapper of `sqlite3_column_database_name()`
     */
    [[nodiscard]] std::optional<std::string> getColumnDatabaseName(int index);

    /**
     * Wrapper of `sqlite3_column_database_name16()`
     */
    [[nodiscard]] std::optional<std::u16string> getColumnDatabaseName16(int index);

    /**
     * Wrapper of `sqlite3_column_table_name()`
     */
    [[nodiscard]] std::optional<std::string> getColumnTableName(int index);

    /**
     * Wrapper of `sqlite3_column_table_name16()`
     */
    [[nodiscard]] std::optional<std::u16string> getColumnTableName16(int index);

    /**
     * Wrapper of `sqlite3_column_origin_name()`
     */
    [[nodiscard]] std::optional<std::string> getColumnOriginName(int index);

    /**
     * Wrapper of `sqlite3_column_origin_name16()`
     */
    [[nodiscard]] std::optional<std::u16string> getColumnOriginName16(int index);
#endif

    /**
     * Wrapper of `sqlite3_column_decltype()`
     */
    [[nodiscard]] std::optional<std::string> getColumnDeclType(int index);

    /**
     * Wrapper of `sqlite3_column_name()`
     */
    [[nodiscard]] std::optional<std::string> getColumnName(int index);

    /**
     * Wrapper of `sqlite3_column_name16()`
     */
    [[nodiscard]] std::optional<std::u16string> getColumnName16(int index);

    /**
     * Wrapper of `sqlite3_stmt_busy()`
     */
    [[nodiscard]] bool isBusy();

    /**
     * Wrapper of `sqlite3_stmt_explain()`
     */
    void setExplainMode(int mode);

    /**
     * Wrapper of `sqlite3_isexplain()`
     */
    [[nodiscard]] int getExplainMode();

    /**
     * Wrapper of `sqlite3_stmt_readonly()`
     */
    [[nodiscard]] bool isReadOnly();

    /** 
     * Wrapper of `sqlite3_stmt_status()`
     */
    [[nodiscard]] int getStatus(int option, bool reset = false);

private:
    sqlite3_stmt *_sqliteStmt;

    static void checkBindOk(int code);

    void checkColumnIndex(int index);
};

}
