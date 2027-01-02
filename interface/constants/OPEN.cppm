module;

#include <sqlite3.h>

export module SQLiteWrapper:constants.OPEN;

#define FLAG constexpr int

export namespace SQLite {
    /**
     * Flags used for opening `SQLite::Database`
     *
     * @{
     */
    
    /**
     * The database is opened in read-only mode.
     *
     * If the database does not already exist, an error is returned.
     */
    FLAG OPEN_READONLY = SQLITE_OPEN_READONLY;

    /**
     * The database is opened in read-write mode.
     *
     * The database is read-only if the file is write protected by the operating system.
     */
    FLAG OPEN_READWRITE = SQLITE_OPEN_READWRITE;

    /**
     * The database is created if it does not already exist.
     */
    FLAG OPEN_CREATE = SQLITE_OPEN_CREATE;

    /** VFS only */
    FLAG OPEN_DELETEONCLOSE = SQLITE_OPEN_DELETEONCLOSE;

    /** VFS only */
    FLAG OPEN_EXCLUSIVE = SQLITE_OPEN_EXCLUSIVE;

    /** VFS only */
    FLAG OPEN_AUTOPROXY = SQLITE_OPEN_AUTOPROXY;

    /**
     * The filename can be interpreted as a URI if this flag is set.
     */
    FLAG OPEN_URI = SQLITE_OPEN_URI;

    /**
     * The database will be opened as an in-memory database.
     */
    FLAG OPEN_MEMORY = SQLITE_OPEN_MEMORY;

    /** VFS only */
    FLAG OPEN_MAIN_DB = SQLITE_OPEN_MAIN_DB;

    /** VFS only */
    FLAG OPEN_TEMP_DB = SQLITE_OPEN_TEMP_DB;

    /** VFS only */
    FLAG OPEN_TRANSIENT_DB = SQLITE_OPEN_TRANSIENT_DB;

    /** VFS only */
    FLAG OPEN_MAIN_JOURNAL = SQLITE_OPEN_MAIN_JOURNAL;

    /** VFS only */
    FLAG OPEN_TEMP_JOURNAL = SQLITE_OPEN_TEMP_JOURNAL;

    /** VFS only */
    FLAG OPEN_SUBJOURNAL = SQLITE_OPEN_SUBJOURNAL;

    /** VFS only */
    FLAG OPEN_SUPER_JOURNAL = SQLITE_OPEN_SUPER_JOURNAL;

    /**
     * Use the "multi-thread" threading mode.
     *
     * This means that separate threads are allowed to use SQLite at the same time,
     * as long as each thread is using a different database connection.
     *
     * @see https://www.sqlite.org/threadsafe.html
     */
    FLAG OPEN_NOMUTEX = SQLITE_OPEN_NOMUTEX;

    /**
     * Use the "serialized" threading mode.
     *
     * Multiple threads can safely attempt to use the same database connection at the same time.
     * (Mutexes will block any actual concurrency, but in this mode there is no harm in trying.)
     *
     * @see https://www.sqlite.org/threadsafe.html
     */
    FLAG OPEN_FULLMUTEX = SQLITE_OPEN_FULLMUTEX;

    /**
     * The database is opened with shared cache enabled
     *
     * The default shared cache setting provided by `SQLite::enableSharedCache` is overridden.
     *
     * The use of shared cache mode is discouraged
     * and hence shared cache capabilities may be omitted from many builds of SQLite.
     * In such cases, this option is a no-op.
     *
     * @see https://www.sqlite.org/sharedcache.html
     */
    FLAG OPEN_SHAREDCACHE = SQLITE_OPEN_SHAREDCACHE;

    /**
     * The database is opened with shared cache disabled.
     *
     * The default shared cache setting provided by `SQLite::enableSharedCache()` is overridden.
     *
     * @see https://www.sqlite.org/sharedcache.html
     */
    FLAG OPEN_PRIVATECACHE = SQLITE_OPEN_PRIVATECACHE;

    /** VFS only */
    FLAG OPEN_WAL = SQLITE_OPEN_WAL;

    /**
     * The database filename is not allowed to contain a symbolic link.
     */
    FLAG OPEN_NOFOLLOW = SQLITE_OPEN_NOFOLLOW;

    /**
     * The database connection comes up in "extended result code mode".
     */
    FLAG OPEN_EXRESCODE = SQLITE_OPEN_EXRESCODE;

    /**
     * @}
     */
}
