module;

#include <sqlite3.h>

export module SQLiteWrapper:constants.RESCODE;

#define RC constexpr int

/* Result codes */
export namespace SQLite {
    /**
     * Successful result
     *
     * The operation was successful and that there were no errors. 
     * Most other result codes indicate an error.
     */
    RC OK = SQLITE_OK;

    /**
     * Generic error
     *
     * A generic error code that is used when no other more specific error code is available.
     */
    RC ERROR = SQLITE_ERROR;

    /**
     * Internal logic error in SQLite
     *
     * In a working version of SQLite, an application should never see this result code. 
     * If application does encounter this result code, it shows that there is a bug in the database engine.
     */
    RC INTERNAL = SQLITE_INTERNAL;

    /**
     * Access permission denied
     *
     * The requested access mode for a newly created database could not be provided.
     */
    RC PERM = SQLITE_PERM;

    /**
     * Callback routine requested an abort.
     *
     * An operation was aborted prior to completion, usually by application request.
     *
     * @see `SQLite::INTERRUPT`
     */
    RC ABORT = SQLITE_ABORT;

    /**
     * The database file is locked.
     *
     * The database file could not be written (or in some cases read)
     * because of concurrent activity by some other database connection,
     * usually a database connection in a separate process.
     */
    RC BUSY = SQLITE_BUSY;

    /**
     * A table in the database is locked.
     *
     * A write operation could not continue because of a conflict within the same database connection
     * or a conflict with a different database connection that uses a shared cache.
     */
    RC LOCKED = SQLITE_LOCKED;

    /**
     * A malloc() failed
     *
     * SQLite was unable to allocate all the memory it needed to complete the operation.
     */
    RC NOMEM = SQLITE_NOMEM;

    /**
     * Attempt to write a readonly database
     *
     * An attempt is made to alter some data for which the current database connection does not have write permission.
     */
    RC READONLY = SQLITE_READONLY;

    /**
     * Operation terminated by sqlite3_interrupt()
     *
     * An operation was interrupted by the `SQLite::Database::interrupt()` interface
     */
    RC INTERRUPT = SQLITE_INTERRUPT;

    /**
     * Some kind of disk I/O error occurred.
     *
     * The operation could not finish because the operating system reported an I/O error.
     *
     * There are many different extended result codes for I/O errors that identify the specific I/O operation that failed.
     */
    RC IOERR = SQLITE_IOERR;

    /**
     * The database disk image is malformed.
     *
     * The database file has been corrupted.
     *
     * @see [How To Corrupt Your Database Files](https://www.sqlite.org/lockingv3.html#how_to_corrupt)
     */
    RC CORRUPT = SQLITE_CORRUPT;

    /** Unknown opcode in sqlite3_file_control() */
    RC NOTFOUND = SQLITE_NOTFOUND;

    /**
     * Insertion failed because database is full.
     *
     * A write could not complete because the disk is full.
     * Note that this error can occur when trying to write information into the main database file,
     * or it can also occur when writing into [temporary disk files](https://www.sqlite.org/tempfiles.html).
     */
    RC FULL = SQLITE_FULL;

    /**
     * Unable to open the database file
     *
     * The file in question might be a primary database file
     * or one of several [temporary disk files](https://www.sqlite.org/tempfiles.html).
     */
    RC CANTOPEN = SQLITE_CANTOPEN;

    /**
     * Database lock protocol error
     *
     * A problem with the file locking protocol used by SQLite.
     */
    RC PROTOCOL = SQLITE_PROTOCOL;

    /**
     * No content
     *
     * Not currently used.
     */
    RC EMPTY = SQLITE_EMPTY;

    /**
     * The database schema changed.
     *
     * If the database schema was changed by some other process in between the time
     * that the statement was prepared and the time the statement was run, this error can result.
     */
    RC SCHEMA = SQLITE_SCHEMA;

    /**
     * String or BLOB exceeds size limit.
     *
     * - A string or BLOB was too large.
     * - Trying to prepare an oversized SQL statement.
     */
    RC TOOBIG = SQLITE_TOOBIG;

    /**
     * Abort due to constraint violation
     *
     * An SQL constraint violation occurred while trying to process an SQL statement.
     */
    RC CONSTRAINT = SQLITE_CONSTRAINT;

    /** Data type mismatch */
    RC MISMATCH = SQLITE_MISMATCH;

    /**
     * Library used incorrectly
     *
     * The application uses any SQLite interface in a way that is undefined or unsupported.
     */
    RC MISUSE = SQLITE_MISUSE;

    /**
     * Uses OS features not supported on host
     *
     * "NOLFS" stands for "NO Large File Support".
     * This error can be returned on systems that do not support large files
     * when the database grows to be larger than what the filesystem can handle.
     */
    RC NOLFS = SQLITE_NOLFS;

    /**
     * Authorization denied
     *
     * The authorizer callback indicates that an SQL statement being prepared is not authorized.
     */
    RC AUTH = SQLITE_AUTH;

    /** Not used */
    RC FORMAT = SQLITE_FORMAT;

    /**
     * Bind parameter / column index out of range
     *
     * The first argument to `SQLite::Statement::bind*()`
     * or `SQLite::Statement::get*()` (column value) out of range.
     */
    RC RANGE = SQLITE_RANGE;

    /** File opened that is not a database file */
    RC NOTADB = SQLITE_NOTADB;

    /**
     * Notifications from sqlite3_log()
     *
     * This result code is not returned by any C/C++ interface.
     * However, SQLite::NOTICE (or rather one of its extended error codes) is sometimes used
     * as the first argument in an `SQLite::log()` callback to indicate that an unusual operation is taking place.
     */
    RC NOTICE = SQLITE_NOTICE;

    /**
     * Warnings from sqlite3_log()
     *
     * This result code is not returned by any C/C++ interface.
     * However, SQLite::WARNING (or rather one of its extended error codes) is sometimes used
     * as the first argument in an `SQLite::log()` callback to indicate
     * that an unusual and possibly ill-advised operation is taking place.
     */
    RC WARNING = SQLITE_WARNING;

    /** sqlite3_step() has another row ready */
    RC ROW = SQLITE_ROW;

    /** sqlite3_step() has finished executing */
    RC DONE = SQLITE_DONE;
}
