module;

#include <sqlite3.h>

export module SQLiteWrapper:constants.EXRESCODE;

#define ERC constexpr int

/* Extended result codes */
export namespace SQLite {
    /**
     * Extended result codes
     *
     * @{
     */
    
    /**
     * An SQL statement could not be prepared because
     * a collating sequence named in that SQL statement could not be located.
     */
    ERC ERROR_MISSING_COLLSEQ = SQLITE_ERROR_MISSING_COLLSEQ;

    /**
     * This is used internally to provoke `SQLite::Database::prepare()`
     * (or one of its sibling routines for creating prepared statements)
     * to try again to prepare a statement that failed with an error on the previous attempt.
     */
    ERC ERROR_RETRY = SQLITE_ERROR_RETRY;

    /**
     * Attempting to start a read transaction on an historical version of the database
     * by using the sqlite3_snapshot_open() interface.
     */
    ERC ERROR_SNAPSHOT = SQLITE_ERROR_SNAPSHOT;

    ERC ERROR_RESERVESIZE = SQLITE_ERROR_RESERVESIZE;
    ERC ERROR_KEY = SQLITE_ERROR_KEY;
    ERC ERROR_UNABLE = SQLITE_ERROR_UNABLE;

    /**
     * An I/O error in the VFS layer while trying to read from a file on disk. 
     *
     * This error might result from a hardware malfunction
     * or because a filesystem became unmounted while the file was open.
     *
     * This is an extended error code for `SQLIte::IOERR`
     */
    ERC IOERR_READ = SQLITE_IOERR_READ;

    /**
     * A read attempt in the VFS layer was unable to obtain as many bytes as was requested.
     * This might be due to a truncated file.
     *
     * This is an extended error code for `SQLite::IOERR`
     */
    ERC IOERR_SHORT_READ = SQLITE_IOERR_SHORT_READ;

    /**
     * An I/O error in the VFS layer while trying to write into a file on disk.
     *
     * This error might result from a hardware malfunction or because
     * a filesystem became unmounted while the file was open.
     *
     * This error should not occur if the filesystem is full
     * as there is a separate error code (`SQLite::FULL`) for that purpose.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_WRITE = SQLITE_IOERR_WRITE;

    /**
     * An I/O error in the VFS layer while trying to flush previously written content
     * out of OS and/or disk-control buffers and into persistent storage.
     *
     * In other words, this code indicates a problem with the `fsync()` system call in unix or the `FlushFileBuffers()` system call in windows.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_FSYNC = SQLITE_IOERR_FSYNC;
    ERC IOERR_DIR_FSYNC = SQLITE_IOERR_DIR_FSYNC;

    /**
     * An I/O error in the VFS layer while trying to changes the size of a file
     * using the `xTruncate` method of the `sqlite3_io_methods` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_TRUNCATE = SQLITE_IOERR_TRUNCATE;

    /**
     * An I/O error in the VFS layer while trying to invoke `fstat()` (or the equivalent) on a file
     * in order to determine information such as the file size or access permissions.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_FSTAT = SQLITE_IOERR_FSTAT;

    /**
     * An I/O error within the `xUnlock` method on the `sqlite3_io_methods` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_UNLOCK = SQLITE_IOERR_UNLOCK;

    /**
     * An I/O error within the `xLock` method on the `sqlite3_io_methods` object
     * while trying to obtain a read lock.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_RDLOCK = SQLITE_IOERR_RDLOCK;

    /**
     * An I/O error within the `xDelete` method on the `sqlite3_vfs` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_DELETE = SQLITE_IOERR_DELETE;

    /** This is no longer used. */
    ERC IOERR_BLOCKED = SQLITE_IOERR_BLOCKED;

    /**
     * This is sometimes returned by the VFS layer to indicate that
     * an operation could not be completed due to the inability to allocate sufficient memory.
     *
     * This error code is normally converted into SQLITE_NOMEM by the higher layers of SQLite
     * before being returned to the application.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_NOMEM = SQLITE_IOERR_NOMEM;

    /**
     * An I/O error within the `xAccess` method on the `sqlite3_vfs` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_ACCESS = SQLITE_IOERR_ACCESS;

    /**
     * An I/O error within the `xCheckReservedLock` method on the `sqlite3_io_methods` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_CHECKRESERVEDLOCK = SQLITE_IOERR_CHECKRESERVEDLOCK;

    /**
     * An I/O error in the advisory file locking logic.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_LOCK = SQLITE_IOERR_LOCK;

    /**
     * An I/O error within the `xClose` method on the `sqlite3_io_methods` object.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_CLOSE = SQLITE_IOERR_CLOSE;

    /** This error code is no longer used. */
    ERC IOERR_DIR_CLOSE = SQLITE_IOERR_DIR_CLOSE;

    /**
     * An I/O error within the `xShmMap` method on the `sqlite3_io_methods` object
     * while trying to open a new shared memory segment.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_SHMOPEN = SQLITE_IOERR_SHMOPEN;

    /**
     * An I/O error within the `xShmMap` method on the `sqlite3_io_methods` object
     * while trying to enlarge a "shm" file as part of WAL mode transaction processing.
     *
     * This error may indicate that the underlying filesystem volume is out of space.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_SHMSIZE = SQLITE_IOERR_SHMSIZE;

    /** This error code is no longer used. */
    ERC IOERR_SHMLOCK = SQLITE_IOERR_SHMLOCK;

    /**
     * An I/O error within the `xShmMap` method on the `sqlite3_io_methods` object
     * while trying to map a shared memory segment into the process address space.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_SHMMAP = SQLITE_IOERR_SHMMAP;

    /**
     * An I/O error within the `xRead` or `xWrite` methods on the `sqlite3_io_methods` object
     * while trying to seek a file descriptor to the beginning point of the file
     * where the read or write is to occur.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_SEEK = SQLITE_IOERR_SEEK;

    /**
     * The `xDelete` method on the `sqlite3_vfs` object failed because the file being deleted does not exist.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_DELETE_NOENT = SQLITE_IOERR_DELETE_NOENT;

    /**
     * An I/O error within the `xFetch` or `xUnfetch` methods on the `sqlite3_io_methods` object
     * while trying to map or unmap part of the database file into the process address space.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_MMAP = SQLITE_IOERR_MMAP;

    /**
     * The VFS is unable to determine a suitable directory in which to place temporary files.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_GETTEMPPATH = SQLITE_IOERR_GETTEMPPATH;

    /**
     * The `cygwin_conv_path()` system call failed.
     *
     * This is an extended error code for `SQLite::IOERR` used only by Cygwin VFS.
     *
     * @see SQLite::CANTOPEN_CONVPATH
     */
    ERC IOERR_CONVPATH = SQLITE_IOERR_CONVPATH;

    /** It is not used by the SQLite core. */
    ERC IOERR_VNODE = SQLITE_IOERR_VNODE;
    
    /** It is not used by the SQLite core. */
    ERC IOERR_AUTH = SQLITE_IOERR_AUTH;

    /**
     * The underlying operating system reported an error on the `SQLITE_FCNTL_BEGIN_ATOMIC_WRITE` file-control.
     *
     * This only comes up when `SQLITE_ENABLE_ATOMIC_WRITE` is enabled and
     * the database is hosted on a filesystem that supports atomic writes.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_BEGIN_ATOMIC = SQLITE_IOERR_BEGIN_ATOMIC;

    /**
     * The underlying operating system reported an error on the `SQLITE_FCNTL_COMMIT_ATOMIC_WRITE` file-control.
     *
     * This only comes up when `SQLITE_ENABLE_ATOMIC_WRITE` is enabled
     * and the database is hosted on a filesystem that supports atomic writes.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_COMMIT_ATOMIC = SQLITE_IOERR_COMMIT_ATOMIC;

    /**
     * The underlying operating system reported an error on the `SQLITE_FCNTL_ROLLBACK_ATOMIC_WRITE` file-control.
     *
     * This only comes up when `SQLITE_ENABLE_ATOMIC_WRITE` is enabled and
     * the database is hosted on a filesystem that supports atomic writes.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_ROLLBACK_ATOMIC = SQLITE_IOERR_ROLLBACK_ATOMIC;

    /**
     * Used only by the [checksum VFS shim](https://www.sqlite.org/cksumvfs.html)
     * to indicate that the checksum on a page of the database file is incorrect.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_DATA = SQLITE_IOERR_DATA;

    /**
     * A seek or read failure was due to the request not falling within the file's boundary
     * rather than an ordinary device failure. 
     *
     * This often indicates a corrupt filesystem.
     *
     * This is an extended error code for `SQLite::IOERR`.
     */
    ERC IOERR_CORRUPTFS = SQLITE_IOERR_CORRUPTFS;

    ERC IOERR_IN_PAGE = SQLITE_IOERR_IN_PAGE;
    ERC IOERR_BADKEY = SQLITE_IOERR_BADKEY;
    ERC IOERR_CODEC = SQLITE_IOERR_CODEC;

    /**
     * Access to an SQLite data record is blocked by another database connection 
     * that is using the same record in shared cache mode.
     */
    ERC LOCKED_SHAREDCACHE = SQLITE_LOCKED_SHAREDCACHE;

    /**
     * This is not used by the SQLite core, but it is available for use by extensions.
     */
    ERC LOCKED_VTAB = SQLITE_LOCKED_VTAB;

    /**
     * An operation could not continue because another process is busy recovering a WAL mode database file following a crash.
     *
     * This error only occurs on WAL mode databases.
     */
    ERC BUSY_RECOVERY = SQLITE_BUSY_RECOVERY;

    /**
     * A database connection tries to promote a read transaction into a write transaction
     * but finds that another database connection has already written to the database
     * and thus invalidated prior reads.
     *
     * This is an extended error code for `SQLite::BUSY`.
     */
    ERC BUSY_SNAPSHOT = SQLITE_BUSY_SNAPSHOT;

    /** A blocking Posix advisory file lock request in the VFS layer failed due to a timeout. */
    ERC BUSY_TIMEOUT = SQLITE_BUSY_TIMEOUT;

    /** This error code is no longer used. */
    ERC CANTOPEN_NOTEMPDIR = SQLITE_CANTOPEN_NOTEMPDIR;
    
    /**
     * A file open operation failed because the file is really a directory.
     *
     * This is an extended error code for `SQLite::CANTOPEN`.
     */
    ERC CANTOPEN_ISDIR = SQLITE_CANTOPEN_ISDIR;

    /**
     * A file open operation failed because the operating system was unable to
     * convert the filename into a full pathname.
     *
     * This is an extended error code for `SQLite::CANTOPEN`
     */
    ERC CANTOPEN_FULLPATH = SQLITE_CANTOPEN_FULLPATH;

    /**
     * The `cygwin_conv_path()` system call failed while trying to open a file.
     *
     * This is an extended error code for `SQLite::CANTOPEN` used only by Cygwin VFS.
     *
     * @see SQLite::IOERR_CONVPATH
     */
    ERC CANTOPEN_CONVPATH = SQLITE_CANTOPEN_CONVPATH;

    /** Not used at this time. */
    ERC CANTOPEN_DIRTYWAL = SQLITE_CANTOPEN_DIRTYWAL;

    /**
     * This is returned by the `SQLite::Database()` interface and its siblings
     * when the `SQLite::OPEN_NOFOLLOW` flag is used and the database file is a symbolic link.
     *
     * This is an extended error code for `SQLite::CANTOPEN`.
     */
    ERC CANTOPEN_SYMLINK = SQLITE_CANTOPEN_SYMLINK;

    /**
     * Content in the virtual table is corrupt.
     *
     * This is an extended error code for `SQLite::CORRUPT`
     */
    ERC CORRUPT_VTAB = SQLITE_CORRUPT_VTAB;
    
    /**
     * The schema of the `sqlite_sequence` table is corrupt.
     *
     * The `sqlite_sequence` table is used to help implement
     * the [AUTOINCREMENT](https://www.sqlite.org/autoinc.html) feature.
     */
    ERC CORRUPT_SEQUENCE = SQLITE_CORRUPT_SEQUENCE;

    /**
     * SQLite detected an entry is or was missing from an index.
     *
     * This is a special case of the `SQLite::CORRUPT` error code that
     * suggests that the problem might be resolved by running the REINDEX command,
     * assuming no other problems exist elsewhere in the database file.
     */
    ERC CORRUPT_INDEX = SQLITE_CORRUPT_INDEX;

    /**
     * A WAL mode database cannot be opened because the database file needs to be recovered
     * and recovery requires write access but only read access is available.
     *
     * This is an extended error code for `SQLite::READONLY`
     */
    ERC READONLY_RECOVERY = SQLITE_READONLY_RECOVERY;

    /**
     * SQLite is unable to obtain a read lock on a WAL mode database because
     * the shared-memory file associated with that database is read-only.
     *
     * This is an extended error code for `SQLITE_READONLY`.
     */
    ERC READONLY_CANTLOCK = SQLITE_READONLY_CANTLOCK;

    /**
     * A database cannot be opened because it has a hot journal that needs to be rolled back
     * but cannot because the database is readonly.
     *
     * This is an extended error code for `SQLite::READONLY`.
     */
    ERC READONLY_ROLLBACK = SQLITE_READONLY_ROLLBACK;

    /**
     * A database cannot be modified because the database file has been moved since it was opened.
     *
     * Any attempt to modify the database might result in database corruption
     * if the processes crashes because the rollback journal would not be correctly named.
     *
     * This is an extended error code for `SQLite::READONLY`.
     */
    ERC READONLY_DBMOVED = SQLITE_READONLY_DBMOVED;

    /**
     * The shared memory region used by WAL mode exists 
     * buts its content is unreliable and unusable by the current process 
     * since the current process does not have write permission on the shared memory region.
     *
     * This result code originates in the `xShmMap` method of a VFS.
     *
     * This result code should not reach the application interface layer.
     
     * This is an extended error code for `SQLite::READONLY`.
     */
    ERC READONLY_CANTINIT = SQLITE_READONLY_CANTINIT;

    /**
     * The database is read-only because process does not have permission
     * to create a journal file in the same directory as the database 
     * and the creation of a journal file is a prerequisite for writing.
     *
     * This is an extended error code for `SQLite::READONLY`.
     */
    ERC READONLY_DIRECTORY = SQLITE_READONLY_DIRECTORY;

    /**
     * An SQL statement aborted because the transaction that was active
     * when the SQL statement first started was rolled back.
     *
     * Pending write operations always fail with this error when a rollback occurs.
     * A ROLLBACK will cause a pending read operation to fail only if
     * the schema was changed within the transaction being rolled back.
     *
     * This is an extended error code for `SQLite::ABORT`.
     */
    ERC ABORT_ROLLBACK = SQLITE_ABORT_ROLLBACK;

    /**
     * A CHECK constraint failed.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_CHECK = SQLITE_CONSTRAINT_CHECK;

    /**
     * A commit hook callback returned non-zero that thus caused the SQL statement to be rolled back.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`
     */
    ERC CONSTRAINT_COMMITHOOK = SQLITE_CONSTRAINT_COMMITHOOK;

    /**
     * A foreign key constraint failed.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_FOREIGNKEY = SQLITE_CONSTRAINT_FOREIGNKEY;

    /** Not currently used by the SQLite core. */
    ERC CONSTRAINT_FUNCTION = SQLITE_CONSTRAINT_FUNCTION;
    
    /**
     * A `NOT NULL` constraint failed.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`
     */
    ERC CONSTRAINT_NOTNULL = SQLITE_CONSTRAINT_NOTNULL;

    /**
     * A `PRIMARY KEY` constraint failed.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_PRIMARYKEY = SQLITE_CONSTRAINT_PRIMARYKEY;

    /**
     * A `RAISE` function within a trigger fired, causing the SQL statement to abort.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_TRIGGER = SQLITE_CONSTRAINT_TRIGGER;

    /**
     * A `UNIQUE` constraint failed.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_UNIQUE = SQLITE_CONSTRAINT_UNIQUE;

    /** Not currently used by the SQLite core. */
    ERC CONSTRAINT_VTAB = SQLITE_CONSTRAINT_VTAB;

    /**
     * A rowid is not unique.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_ROWID = SQLITE_CONSTRAINT_ROWID;

    /**
     * An `UPDATE` trigger attempted to delete the row that was being updated in the middle of the update.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_PINNED = SQLITE_CONSTRAINT_PINNED;

    /**
     * An insert or update attempted to store a value inconsistent with the column's declared type
     * in a table defined as STRICT.
     *
     * This is an extended error code for `SQLite::CONSTRAINT`.
     */
    ERC CONSTRAINT_DATATYPE = SQLITE_CONSTRAINT_DATATYPE;

    /**
     * This result code is passed to the callback of `SQLite::log()` when a WAL mode database file is recovered.
     */
    ERC NOTICE_RECOVER_WAL = SQLITE_NOTICE_RECOVER_WAL;

    /**
     * This result code is passed to the callback of `SQLite::log()` when a hot journal is rolled back.
     */
    ERC NOTICE_RECOVER_ROLLBACK = SQLITE_NOTICE_RECOVER_ROLLBACK;
    ERC NOTICE_RBU = SQLITE_NOTICE_RBU;

    /**
     * This result code is passed to the callback of `SQLite::log()` whenever automatic indexing is used.
     *
     * This can serve as a warning to application designers that the database might benefit from additional indexes.
     */
    ERC WARNING_AUTOINDEX = SQLITE_WARNING_AUTOINDEX;

    /**
     * This is an extended error code for `SQLite::AUTH`
     *
     * An operation was attempted on a database for which the logged in user lacks sufficient authorization.
     */
    ERC AUTH_USER = SQLITE_AUTH_USER;

    /**
     * The extension remains loaded into the process address space after the database connection closes.
     */
    ERC OK_LOAD_PERMANENTLY = SQLITE_OK_LOAD_PERMANENTLY;

    /**
     * @}
     */
}
