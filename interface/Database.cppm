module;

#include <cstdint>
#include <optional>
#include <string_view>
#include <sqlite3.h>

export module SQLiteWrapper:database;

import :statement;
import :blob;
import :common;

export namespace SQLite {

/** Wrapper of `sqlite3`  */
class Database {
public:
    /**
     * Open a database connection.
     *
     * @param fileName Use `:memory:` to create an in-memory database.
     * @throws SQLite::Error if failed to open database
     */
    explicit Database(const char* fileName);

    /**
     * Open a database connection.
     *
     * @param fileName Use `:memory:` to create an in-memory database.
     * @throws SQLite::Error if failed to open database
     */
    explicit Database(const char16_t* fileName);

    /**
     * Open a database connection.
     *
     * @param fileName Use `:memory:` to create an in-memory database.
     * @param flags `SQLite::OPEN` flags
     * @throws SQLite::Error if failed to open database
     */
    explicit Database(
        const char* fileName, int flags, const char *vfs = nullptr
    );

    Database(Database&) = delete("Copying an SQLite::Database is not allowed");

    ~Database();

    /**
     * Prepare, step and close a statement
     */
    int execute(std::string_view) const;

    /**
     * Wrapper of `sqlite3_prepare_v3()`
     *
     * @param flags one of `SQLite::PREPARE`
     */
    [[nodiscard]] Statement prepare(std::string_view sql, unsigned int flags = 0) const;

    /**
     * Wrapper of `sqlite3_prepare16_v3()`
     *
     * @param flags one of `SQLite::PREPARE`
     */
    [[nodiscard]] Statement prepare(std::u16string_view sql, unsigned int flags = 0) const;

    /**
     * Wrapper of `sqlite3_db_config()`
     *
     * @param option one of `SQLite::DBCONFIG`
     */
    void configure(int option, ...);

    /**
     * Wrapper of `sqlite3_db_name()`
     *
     * @param index 0 means the main database file, 1 is the "temp" schema.
     *     Larger values of N correspond to various ATTACH-ed databases.
     */
    std::optional<std::string> getName(int index);

    /**
     * Wrapper of `sqlite3_db_readonly()`
     *
     * An overload function without parameter is provided,
     * which returns whether the main database is read-only.
     *
     * @returns `true` if the specified database is read-only.
     * @throws SQLite::Error if the specified database doesn't exist.
     */
    bool isReadOnly(const char* dbName);

    /**
     * Wrapper of `sqlite3_db_readonly()`
     *
     * An overload function is provided, which accepts a `dbName` parameter
     * and returns whether specified database is read-only.
     *
     * @returns `true` if the main database is read-only.
     */
    bool isReadOnly();

    /**
     * Wrapper of `sqlite3_db_release_memory()`
     * 
     * It attempts to free as much heap memory as possible from this database connection.
     *
     * This interface is in effect even when the `SQLITE_ENABLE_MEMORY_MANAGEMENT`
     * compile-time option is omitted.
     *
     * @returns the number of bytes actually freed,
     *   which might be more or less than the amount requested.
     * @see SQLite::releaseMemory()
     */
    void releaseMemory();

    /**
     * Wrapper of `sqlite3_db_status()`
     *
     * Retrieves runtime status information about this database connection.
     *
     * @param option one of the `SQLite::DBSTATUS` options.
     * @param reset if true, the highest instantaneous value is reset back down to the current value.
     * @see getStatus64()
     * @see SQLite::getStatus()
     */
    Status<int> getStatus(int option, bool reset);

    /**
     * Wrapper of `sqlite_db_status64()`
     * 
     * @see getStatus()
     */
    Status<int64_t> getStatus64(int option, bool reset);

    /**
     * Wrapper of `sqlite3_get_autocommit()`
     */
    bool getAutoCommit();

    /**
     * Wrapper of `sqlite_errcode()`
     *
     * @see SQLite::RC
     */
    int getErrorCode();

    /**
     * Wrapper of `sqlite_extended_errcode()`
     *
     * It always returns the extended result code even when extended result codes are disabled.
     *
     * @see SQLite::ERC
     */
    int getExtendedErrorCode();

    /**
     * Wrapper of `sqlite_errmsg()`
     */
    std::optional<std::string> getErrorMessage();
    
    /**
     * Wrapper of `sqlite_errmsg16()`
     */
    std::optional<std::u16string> getErrorMessage16();

    /**
     * Wrapper of `sqlite3_error_offset()`
     *
     * If the most recent error references a specific token in the input SQL,
     * this function returns the byte offset of the start of that token.
     * The byte offset returned assumes that the input SQL is UTF-8.
     *
     * If the most recent error does not reference a specific token in the input SQL,
     * then -1 will be returned.
     */
    int getErrorOffset();

    /**
     * Wrapper of `sqlite3_set_errmsg()`
     *
     * @param message will be copied to SQLite's internal memory.
     */
    void setErrorMessage(int code, const char* message);

    /**
     * Wrapper of `sqlite3_db_cacheflush()`
     *
     * Any dirty pages in the pager-cache that are not currently in use are written out to disk.
     */
    void flushCache();

    /**
     * Open A BLOB For Incremental I/O
     *
     * @param db For attached databases,
     *   this is the name that appears after the `AS` keyword in the `ATTACH` statement. \n
     *   For the main database file, the database name is "main". \n
     *   For TEMP tables, the database name is "temp".
     * @param flags 0 for read-only access, otherwise read-write.
     */
    Blob openBlob(
        const char* db, const char* table, const char* column, int64_t row, int flags
    );

    /**
     * Open A BLOB For Incremental I/O
     *
     * @see openBlob()
     */
    BlobStream openBlobAsStream(
        const char* db, const char* table, const char* column, int64_t row, int flags
    );

    /**
     * Wrapper of `sqlite3_interrupt()`
     */
    void interrupt();

    /** Gets the internal `sqlite3` database handle */
    [[nodiscard]] sqlite3* getSQLiteHandle() const;

private:
    sqlite3 *_sqliteDb = nullptr;

    sqlite3_blob* openBlobRaw(
        const char* db, const char* table, const char* column, int64_t row, int flags
    );

    void checkOpenSuccess(int ret);

    static void checkPrepareOk(int ret);
};

}
