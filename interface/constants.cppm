module;

#include <sqlite3.h>

export module SQLiteWrapper:constants;

export namespace SQLite {
    using BindDestructor = void(*)(void *);

    constexpr BindDestructor STATIC = SQLITE_STATIC;

    const BindDestructor TRANSIENT = SQLITE_TRANSIENT;
}

/** Result codes */
export namespace SQLite::RC {
    /** Successful result */
    constexpr int OK = SQLITE_OK;

    /** Generic error */
    constexpr int ERROR = SQLITE_ERROR;

    /** Internal logic error in SQLite */
    constexpr int INTERNAL = SQLITE_INTERNAL;

    /** Access permission denied */
    constexpr int PERM = SQLITE_PERM;

    /** Callback routine requested an abort */
    constexpr int ABORT = SQLITE_ABORT;

    /** The database file is locked */
    constexpr int BUSY = SQLITE_BUSY;

    /** A table in the database is locked */
    constexpr int LOCKED = SQLITE_LOCKED;

    /** A malloc() failed */
    constexpr int NOMEM = SQLITE_NOMEM;

    /** Attempt to write a readonly database */
    constexpr int READONLY = SQLITE_READONLY;

    /** Operation terminated by sqlite3_interrupt()*/
    constexpr int INTERRUPT = SQLITE_INTERRUPT;

    /** Some kind of disk I/O error occurred */
    constexpr int IOERR = SQLITE_IOERR;

    /** The database disk image is malformed */
    constexpr int CORRUPT = SQLITE_CORRUPT;

    /** Unknown opcode in sqlite3_file_control() */
    constexpr int NOTFOUND = SQLITE_NOTFOUND;

    /** Insertion failed because database is full */
    constexpr int FULL = SQLITE_FULL;

    /** Unable to open the database file */
    constexpr int CANTOPEN = SQLITE_CANTOPEN;

    /** Database lock protocol error */
    constexpr int PROTOCOL = SQLITE_PROTOCOL;

    /** No content */
    constexpr int EMPTY = SQLITE_EMPTY;

    /** The database schema changed */
    constexpr int SCHEMA = SQLITE_SCHEMA;

    /** String or BLOB exceeds size limit */
    constexpr int TOOBIG = SQLITE_TOOBIG;

    /** Abort due to constraint violation */
    constexpr int CONSTRAINT = SQLITE_CONSTRAINT;

    /** Data type mismatch */
    constexpr int MISMATCH = SQLITE_MISMATCH;

    /** Library used incorrectly */
    constexpr int MISUSE = SQLITE_MISUSE;

    /** Uses OS features not supported on host */
    constexpr int NOLFS = SQLITE_NOLFS;

    /** Authorization denied */
    constexpr int AUTH = SQLITE_AUTH;

    /** Not used */
    constexpr int FORMAT = SQLITE_FORMAT;

    /** 2nd parameter to sqlite3_bind out of range */
    constexpr int RANGE = SQLITE_RANGE;

    /** File opened that is not a database file */
    constexpr int NOTADB = SQLITE_NOTADB;

    /** Notifications from sqlite3_log() */
    constexpr int NOTICE = SQLITE_NOTICE;

    /** Warnings from sqlite3_log() */
    constexpr int WARNING = SQLITE_WARNING;

    /** sqlite3_step() has another row ready */
    constexpr int ROW = SQLITE_ROW;

    /** sqlite3_step() has finished executing */
    constexpr int DONE = SQLITE_DONE;

}

/** Extended result codes */
export namespace SQLite::ERC {
    constexpr int ERROR_MISSING_COLLSEQ = SQLITE_ERROR_MISSING_COLLSEQ;
    constexpr int ERROR_RETRY = SQLITE_ERROR_RETRY;
    constexpr int ERROR_SNAPSHOT = SQLITE_ERROR_SNAPSHOT;
    constexpr int ERROR_RESERVESIZE = SQLITE_ERROR_RESERVESIZE;
    constexpr int ERROR_KEY = SQLITE_ERROR_KEY;
    constexpr int ERROR_UNABLE = SQLITE_ERROR_UNABLE;
    constexpr int IOERR_READ = SQLITE_IOERR_READ;
    constexpr int IOERR_SHORT_READ = SQLITE_IOERR_SHORT_READ;
    constexpr int IOERR_WRITE = SQLITE_IOERR_WRITE;
    constexpr int IOERR_FSYNC = SQLITE_IOERR_FSYNC;
    constexpr int IOERR_DIR_FSYNC = SQLITE_IOERR_DIR_FSYNC;
    constexpr int IOERR_TRUNCATE = SQLITE_IOERR_TRUNCATE;
    constexpr int IOERR_FSTAT = SQLITE_IOERR_FSTAT;
    constexpr int IOERR_UNLOCK = SQLITE_IOERR_UNLOCK;
    constexpr int IOERR_RDLOCK = SQLITE_IOERR_RDLOCK;
    constexpr int IOERR_DELETE = SQLITE_IOERR_DELETE;
    constexpr int IOERR_BLOCKED = SQLITE_IOERR_BLOCKED;
    constexpr int IOERR_NOMEM = SQLITE_IOERR_NOMEM;
    constexpr int IOERR_ACCESS = SQLITE_IOERR_ACCESS;
    constexpr int IOERR_CHECKRESERVEDLOCK = SQLITE_IOERR_CHECKRESERVEDLOCK;
    constexpr int IOERR_LOCK = SQLITE_IOERR_LOCK;
    constexpr int IOERR_CLOSE = SQLITE_IOERR_CLOSE;
    constexpr int IOERR_DIR_CLOSE = SQLITE_IOERR_DIR_CLOSE;
    constexpr int IOERR_SHMOPEN = SQLITE_IOERR_SHMOPEN;
    constexpr int IOERR_SHMSIZE = SQLITE_IOERR_SHMSIZE;
    constexpr int IOERR_SHMLOCK = SQLITE_IOERR_SHMLOCK;
    constexpr int IOERR_SHMMAP = SQLITE_IOERR_SHMMAP;
    constexpr int IOERR_SEEK = SQLITE_IOERR_SEEK;
    constexpr int IOERR_DELETE_NOENT = SQLITE_IOERR_DELETE_NOENT;
    constexpr int IOERR_MMAP = SQLITE_IOERR_MMAP;
    constexpr int IOERR_GETTEMPPATH = SQLITE_IOERR_GETTEMPPATH;
    constexpr int IOERR_CONVPATH = SQLITE_IOERR_CONVPATH;
    constexpr int IOERR_VNODE = SQLITE_IOERR_VNODE;
    constexpr int IOERR_AUTH = SQLITE_IOERR_AUTH;
    constexpr int IOERR_BEGIN_ATOMIC = SQLITE_IOERR_BEGIN_ATOMIC;
    constexpr int IOERR_COMMIT_ATOMIC = SQLITE_IOERR_COMMIT_ATOMIC;
    constexpr int IOERR_ROLLBACK_ATOMIC = SQLITE_IOERR_ROLLBACK_ATOMIC;
    constexpr int IOERR_DATA = SQLITE_IOERR_DATA;
    constexpr int IOERR_CORRUPTFS = SQLITE_IOERR_CORRUPTFS;
    constexpr int IOERR_IN_PAGE = SQLITE_IOERR_IN_PAGE;
    constexpr int IOERR_BADKEY = SQLITE_IOERR_BADKEY;
    constexpr int IOERR_CODEC = SQLITE_IOERR_CODEC;
    constexpr int LOCKED_SHAREDCACHE = SQLITE_LOCKED_SHAREDCACHE;
    constexpr int LOCKED_VTAB = SQLITE_LOCKED_VTAB;
    constexpr int BUSY_RECOVERY = SQLITE_BUSY_RECOVERY;
    constexpr int BUSY_SNAPSHOT = SQLITE_BUSY_SNAPSHOT;
    constexpr int BUSY_TIMEOUT = SQLITE_BUSY_TIMEOUT;
    constexpr int CANTOPEN_NOTEMPDIR = SQLITE_CANTOPEN_NOTEMPDIR;
    constexpr int CANTOPEN_ISDIR = SQLITE_CANTOPEN_ISDIR;
    constexpr int CANTOPEN_FULLPATH = SQLITE_CANTOPEN_FULLPATH;
    constexpr int CANTOPEN_CONVPATH = SQLITE_CANTOPEN_CONVPATH;
    constexpr int CANTOPEN_DIRTYWAL = SQLITE_CANTOPEN_DIRTYWAL;
    constexpr int CANTOPEN_SYMLINK = SQLITE_CANTOPEN_SYMLINK;
    constexpr int CORRUPT_VTAB = SQLITE_CORRUPT_VTAB;
    constexpr int CORRUPT_SEQUENCE = SQLITE_CORRUPT_SEQUENCE;
    constexpr int CORRUPT_INDEX = SQLITE_CORRUPT_INDEX;
    constexpr int READONLY_RECOVERY = SQLITE_READONLY_RECOVERY;
    constexpr int READONLY_CANTLOCK = SQLITE_READONLY_CANTLOCK;
    constexpr int READONLY_ROLLBACK = SQLITE_READONLY_ROLLBACK;
    constexpr int READONLY_DBMOVED = SQLITE_READONLY_DBMOVED;
    constexpr int READONLY_CANTINIT = SQLITE_READONLY_CANTINIT;
    constexpr int READONLY_DIRECTORY = SQLITE_READONLY_DIRECTORY;
    constexpr int ABORT_ROLLBACK = SQLITE_ABORT_ROLLBACK;
    constexpr int CONSTRAINT_CHECK = SQLITE_CONSTRAINT_CHECK;
    constexpr int CONSTRAINT_COMMITHOOK = SQLITE_CONSTRAINT_COMMITHOOK;
    constexpr int CONSTRAINT_FOREIGNKEY = SQLITE_CONSTRAINT_FOREIGNKEY;
    constexpr int CONSTRAINT_FUNCTION = SQLITE_CONSTRAINT_FUNCTION;
    constexpr int CONSTRAINT_NOTNULL = SQLITE_CONSTRAINT_NOTNULL;
    constexpr int CONSTRAINT_PRIMARYKEY = SQLITE_CONSTRAINT_PRIMARYKEY;
    constexpr int CONSTRAINT_TRIGGER = SQLITE_CONSTRAINT_TRIGGER;
    constexpr int CONSTRAINT_UNIQUE = SQLITE_CONSTRAINT_UNIQUE;
    constexpr int CONSTRAINT_VTAB = SQLITE_CONSTRAINT_VTAB;
    constexpr int CONSTRAINT_ROWID = SQLITE_CONSTRAINT_ROWID;
    constexpr int CONSTRAINT_PINNED = SQLITE_CONSTRAINT_PINNED;
    constexpr int CONSTRAINT_DATATYPE = SQLITE_CONSTRAINT_DATATYPE;
    constexpr int NOTICE_RECOVER_WAL = SQLITE_NOTICE_RECOVER_WAL;
    constexpr int NOTICE_RECOVER_ROLLBACK = SQLITE_NOTICE_RECOVER_ROLLBACK;
    constexpr int NOTICE_RBU = SQLITE_NOTICE_RBU;
    constexpr int WARNING_AUTOINDEX = SQLITE_WARNING_AUTOINDEX;
    constexpr int AUTH_USER = SQLITE_AUTH_USER;
    constexpr int OK_LOAD_PERMANENTLY = SQLITE_OK_LOAD_PERMANENTLY;
}

export namespace SQLite::OPEN {
    /** Ok for sqlite3_open_v2() */
    constexpr int READONLY = SQLITE_OPEN_READONLY;

    /** Ok for sqlite3_open_v2() */
    constexpr int READWRITE = SQLITE_OPEN_READWRITE;

    /** Ok for sqlite3_open_v2() */
    constexpr int CREATE = SQLITE_OPEN_CREATE;

    /** VFS only */
    constexpr int DELETEONCLOSE = SQLITE_OPEN_DELETEONCLOSE;

    /** VFS only */
    constexpr int EXCLUSIVE = SQLITE_OPEN_EXCLUSIVE;

    /** VFS only */
    constexpr int AUTOPROXY = SQLITE_OPEN_AUTOPROXY;

    /** Ok for sqlite3_open_v2() */
    constexpr int URI = SQLITE_OPEN_URI;

    /** Ok for sqlite3_open_v2() */
    constexpr int MEMORY = SQLITE_OPEN_MEMORY;

    /** VFS only */
    constexpr int MAIN_DB = SQLITE_OPEN_MAIN_DB;

    /** VFS only */
    constexpr int TEMP_DB = SQLITE_OPEN_TEMP_DB;

    /** VFS only */
    constexpr int TRANSIENT_DB = SQLITE_OPEN_TRANSIENT_DB;

    /** VFS only */
    constexpr int MAIN_JOURNAL = SQLITE_OPEN_MAIN_JOURNAL;

    /** VFS only */
    constexpr int TEMP_JOURNAL = SQLITE_OPEN_TEMP_JOURNAL;

    /** VFS only */
    constexpr int SUBJOURNAL = SQLITE_OPEN_SUBJOURNAL;

    /** VFS only */
    constexpr int SUPER_JOURNAL = SQLITE_OPEN_SUPER_JOURNAL;

    /** Ok for sqlite3_open_v2() */
    constexpr int NOMUTEX = SQLITE_OPEN_NOMUTEX;

    /** Ok for sqlite3_open_v2() */
    constexpr int FULLMUTEX = SQLITE_OPEN_FULLMUTEX;

    /** Ok for sqlite3_open_v2() */
    constexpr int SHAREDCACHE = SQLITE_OPEN_SHAREDCACHE;

    /** Ok for sqlite3_open_v2() */
    constexpr int PRIVATECACHE = SQLITE_OPEN_PRIVATECACHE;

    /** VFS only */
    constexpr int WAL = SQLITE_OPEN_WAL;

    /** Ok for sqlite3_open_v2() */
    constexpr int NOFOLLOW = SQLITE_OPEN_NOFOLLOW;

    /** Extended result codes */
    constexpr int EXRESCODE = SQLITE_OPEN_EXRESCODE;

}

export namespace SQLite::CARRAY {
    /** Data is 32-bit signed integers */
    constexpr int INT32 = SQLITE_CARRAY_INT32;

    /** Data is 64-bit signed integers */
    constexpr int INT64 = SQLITE_CARRAY_INT64;

    /** Data is doubles */
    constexpr int DOUBLE = SQLITE_CARRAY_DOUBLE;

    /** Data is char* */
    constexpr int TEXT = SQLITE_CARRAY_TEXT;

    /** Data is struct iovec */
    constexpr int BLOB = SQLITE_CARRAY_BLOB;

}

export namespace SQLite::ENCODING {
    /** IMP: R-37514-35566 */
    constexpr int UTF8 = SQLITE_UTF8;

    /** IMP: R-03371-37637 */
    constexpr int UTF16LE = SQLITE_UTF16LE;

    /** IMP: R-51971-34154 */
    constexpr int UTF16BE = SQLITE_UTF16BE;

    /** Use native byte order */
    constexpr int UTF16 = SQLITE_UTF16;

    /** Deprecated */
    constexpr int ANY = SQLITE_ANY;

    /** sqlite3_create_collation only */
    constexpr int UTF16_ALIGNED = SQLITE_UTF16_ALIGNED;

    /** Zero-terminated UTF8 */
    constexpr int UTF8_ZT = SQLITE_UTF8_ZT;
}

export namespace SQLite::FCNTL {
    constexpr int LOCKSTATE = SQLITE_FCNTL_LOCKSTATE;
    constexpr int GET_LOCKPROXYFILE = SQLITE_FCNTL_GET_LOCKPROXYFILE;
    constexpr int SET_LOCKPROXYFILE = SQLITE_FCNTL_SET_LOCKPROXYFILE;
    constexpr int LAST_ERRNO = SQLITE_FCNTL_LAST_ERRNO;
    constexpr int SIZE_HINT = SQLITE_FCNTL_SIZE_HINT;
    constexpr int CHUNK_SIZE = SQLITE_FCNTL_CHUNK_SIZE;
    constexpr int FILE_POINTER = SQLITE_FCNTL_FILE_POINTER;
    constexpr int SYNC_OMITTED = SQLITE_FCNTL_SYNC_OMITTED;
    constexpr int WIN32_AV_RETRY = SQLITE_FCNTL_WIN32_AV_RETRY;
    constexpr int PERSIST_WAL = SQLITE_FCNTL_PERSIST_WAL;
    constexpr int OVERWRITE = SQLITE_FCNTL_OVERWRITE;
    constexpr int VFSNAME = SQLITE_FCNTL_VFSNAME;
    constexpr int POWERSAFE_OVERWRITE = SQLITE_FCNTL_POWERSAFE_OVERWRITE;
    constexpr int PRAGMA = SQLITE_FCNTL_PRAGMA;
    constexpr int BUSYHANDLER = SQLITE_FCNTL_BUSYHANDLER;
    constexpr int TEMPFILENAME = SQLITE_FCNTL_TEMPFILENAME;
    constexpr int MMAP_SIZE = SQLITE_FCNTL_MMAP_SIZE;
    constexpr int TRACE = SQLITE_FCNTL_TRACE;
    constexpr int HAS_MOVED = SQLITE_FCNTL_HAS_MOVED;
    constexpr int SYNC = SQLITE_FCNTL_SYNC;
    constexpr int COMMIT_PHASETWO = SQLITE_FCNTL_COMMIT_PHASETWO;
    constexpr int WIN32_SET_HANDLE = SQLITE_FCNTL_WIN32_SET_HANDLE;
    constexpr int WAL_BLOCK = SQLITE_FCNTL_WAL_BLOCK;
    constexpr int ZIPVFS = SQLITE_FCNTL_ZIPVFS;
    constexpr int RBU = SQLITE_FCNTL_RBU;
    constexpr int VFS_POINTER = SQLITE_FCNTL_VFS_POINTER;
    constexpr int JOURNAL_POINTER = SQLITE_FCNTL_JOURNAL_POINTER;
    constexpr int WIN32_GET_HANDLE = SQLITE_FCNTL_WIN32_GET_HANDLE;
    constexpr int PDB = SQLITE_FCNTL_PDB;
    constexpr int BEGIN_ATOMIC_WRITE = SQLITE_FCNTL_BEGIN_ATOMIC_WRITE;
    constexpr int COMMIT_ATOMIC_WRITE = SQLITE_FCNTL_COMMIT_ATOMIC_WRITE;
    constexpr int ROLLBACK_ATOMIC_WRITE = SQLITE_FCNTL_ROLLBACK_ATOMIC_WRITE;
    constexpr int LOCK_TIMEOUT = SQLITE_FCNTL_LOCK_TIMEOUT;
    constexpr int DATA_VERSION = SQLITE_FCNTL_DATA_VERSION;
    constexpr int SIZE_LIMIT = SQLITE_FCNTL_SIZE_LIMIT;
    constexpr int CKPT_DONE = SQLITE_FCNTL_CKPT_DONE;
    constexpr int RESERVE_BYTES = SQLITE_FCNTL_RESERVE_BYTES;
    constexpr int CKPT_START = SQLITE_FCNTL_CKPT_START;
    constexpr int EXTERNAL_READER = SQLITE_FCNTL_EXTERNAL_READER;
    constexpr int CKSM_FILE = SQLITE_FCNTL_CKSM_FILE;
    constexpr int RESET_CACHE = SQLITE_FCNTL_RESET_CACHE;
    constexpr int NULL_IO = SQLITE_FCNTL_NULL_IO;
    constexpr int BLOCK_ON_CONNECT = SQLITE_FCNTL_BLOCK_ON_CONNECT;
    constexpr int FILESTAT = SQLITE_FCNTL_FILESTAT;
}

/** Authorizer Action Codes */
export namespace SQLite::AAC {
    constexpr int CREATE_INDEX = SQLITE_CREATE_INDEX;
    constexpr int CREATE_TABLE = SQLITE_CREATE_TABLE;
    constexpr int CREATE_TEMP_INDEX = SQLITE_CREATE_TEMP_INDEX;
    constexpr int CREATE_TEMP_TABLE = SQLITE_CREATE_TEMP_TABLE;
    constexpr int CREATE_TEMP_TRIGGER = SQLITE_CREATE_TEMP_TRIGGER;
    constexpr int CREATE_TEMP_VIEW = SQLITE_CREATE_TEMP_VIEW;
    constexpr int CREATE_TRIGGER = SQLITE_CREATE_TRIGGER;
    constexpr int CREATE_VIEW = SQLITE_CREATE_VIEW;
    constexpr int DELETE = SQLITE_DELETE;
    constexpr int DROP_INDEX = SQLITE_DROP_INDEX;
    constexpr int DROP_TABLE = SQLITE_DROP_TABLE;
    constexpr int DROP_TEMP_INDEX = SQLITE_DROP_TEMP_INDEX;
    constexpr int DROP_TEMP_TABLE = SQLITE_DROP_TEMP_TABLE;
    constexpr int DROP_TEMP_TRIGGER = SQLITE_DROP_TEMP_TRIGGER;
    constexpr int DROP_TEMP_VIEW = SQLITE_DROP_TEMP_VIEW;
    constexpr int DROP_TRIGGER = SQLITE_DROP_TRIGGER;
    constexpr int DROP_VIEW = SQLITE_DROP_VIEW;
    constexpr int INSERT = SQLITE_INSERT;
    constexpr int PRAGMA = SQLITE_PRAGMA;
    constexpr int READ = SQLITE_READ;
    constexpr int SELECT = SQLITE_SELECT;
    constexpr int TRANSACTION = SQLITE_TRANSACTION;
    constexpr int UPDATE = SQLITE_UPDATE;
    constexpr int ATTACH = SQLITE_ATTACH;
    constexpr int DETACH = SQLITE_DETACH;
    constexpr int ALTER_TABLE = SQLITE_ALTER_TABLE;
    constexpr int REINDEX = SQLITE_REINDEX;
    constexpr int ANALYZE = SQLITE_ANALYZE;
    constexpr int CREATE_VTABLE = SQLITE_CREATE_VTABLE;
    constexpr int DROP_VTABLE = SQLITE_DROP_VTABLE;
    constexpr int FUNCTION = SQLITE_FUNCTION;
    constexpr int SAVEPOINT = SQLITE_SAVEPOINT;
    constexpr int RECURSIVE = SQLITE_RECURSIVE;
}

export namespace SQLite::DATATYPE {
    constexpr int INTEGER = SQLITE_INTEGER;
    constexpr int FLOAT = SQLITE_FLOAT;
    constexpr int BLOB = SQLITE_BLOB;
    constexpr int NULL = SQLITE_NULL;
    constexpr int TEXT = SQLITE_TEXT;
}

/** Mutex types */
export namespace SQLite::MUTEX {
    constexpr int FAST = SQLITE_MUTEX_FAST;

    constexpr int RECURSIVE = SQLITE_MUTEX_RECURSIVE;

    constexpr int STATIC_MAIN = SQLITE_MUTEX_STATIC_MAIN;

    /** sqlite3_malloc() */
    constexpr int STATIC_MEM = SQLITE_MUTEX_STATIC_MEM;

    /** NOT USED */
    constexpr int STATIC_MEM2 = SQLITE_MUTEX_STATIC_MEM2;

    /** sqlite3BtreeOpen() */
    constexpr int STATIC_OPEN = SQLITE_MUTEX_STATIC_OPEN;

    /** sqlite3_randomness() */
    constexpr int STATIC_PRNG = SQLITE_MUTEX_STATIC_PRNG;

    /** lru page list */
    constexpr int STATIC_LRU = SQLITE_MUTEX_STATIC_LRU;

    /** NOT USED */
    constexpr int STATIC_LRU2 = SQLITE_MUTEX_STATIC_LRU2;

    /** sqlite3PageMalloc() */
    constexpr int STATIC_PMEM = SQLITE_MUTEX_STATIC_PMEM;

    /** For use by application */
    constexpr int STATIC_APP1 = SQLITE_MUTEX_STATIC_APP1;

    /** For use by application */
    constexpr int STATIC_APP2 = SQLITE_MUTEX_STATIC_APP2;

    /** For use by application */
    constexpr int STATIC_APP3 = SQLITE_MUTEX_STATIC_APP3;

    /** For use by built-in VFS */
    constexpr int STATIC_VFS1 = SQLITE_MUTEX_STATIC_VFS1;

    /** For use by extension VFS */
    constexpr int STATIC_VFS2 = SQLITE_MUTEX_STATIC_VFS2;

    /** For use by application VFS */
    constexpr int STATIC_VFS3 = SQLITE_MUTEX_STATIC_VFS3;

}

/** Control Flags For `sqlite3_result_str()` */
export namespace SQLite::RESULT_STR {
    /** Results copied.  Dynamic string unchanged */
    constexpr int COPY = SQLITE_COPY;

    /** Results transfered.  Dynamic string reset */
    constexpr int XFER = SQLITE_XFER;

    /** Like SQLITE_XFER, plus dynamic string freed */
    constexpr int FINISH = SQLITE_FINISH;
}

/** Virtual Table Configuration Options */
export namespace SQLite::VTAB {
    constexpr int CONSTRAINT_SUPPORT = SQLITE_VTAB_CONSTRAINT_SUPPORT;
    constexpr int INNOCUOUS = SQLITE_VTAB_INNOCUOUS;
    constexpr int DIRECTONLY = SQLITE_VTAB_DIRECTONLY;
    constexpr int USES_ALL_SCHEMAS = SQLITE_VTAB_USES_ALL_SCHEMAS;
}

/** Allowed return values from `sqlite3_txn_state()` */
export namespace SQLite::TXN {
    constexpr int NONE = SQLITE_TXN_NONE;
    constexpr int READ = SQLITE_TXN_READ;
    constexpr int WRITE = SQLITE_TXN_WRITE;
}

/** SQL Trace Event Codes */
export namespace SQLite::TRACE {
    constexpr int STMT = SQLITE_TRACE_STMT;
    constexpr int PROFILE = SQLITE_TRACE_PROFILE;
    constexpr int ROW = SQLITE_TRACE_ROW;
    constexpr int CLOSE = SQLITE_TRACE_CLOSE;
}

/** Testing Interface Operation Codes */
export namespace SQLite::TESTCTRL {
    constexpr int FIRST = SQLITE_TESTCTRL_FIRST;
    constexpr int PRNG_SAVE = SQLITE_TESTCTRL_PRNG_SAVE;
    constexpr int PRNG_RESTORE = SQLITE_TESTCTRL_PRNG_RESTORE;
    constexpr int PRNG_RESET = SQLITE_TESTCTRL_PRNG_RESET;
    constexpr int FK_NO_ACTION = SQLITE_TESTCTRL_FK_NO_ACTION;
    constexpr int BITVEC_TEST = SQLITE_TESTCTRL_BITVEC_TEST;
    constexpr int FAULT_INSTALL = SQLITE_TESTCTRL_FAULT_INSTALL;
    constexpr int BENIGN_MALLOC_HOOKS = SQLITE_TESTCTRL_BENIGN_MALLOC_HOOKS;
    constexpr int PENDING_BYTE = SQLITE_TESTCTRL_PENDING_BYTE;
    constexpr int ASSERT = SQLITE_TESTCTRL_ASSERT;
    constexpr int ALWAYS = SQLITE_TESTCTRL_ALWAYS;
    constexpr int RESERVE = SQLITE_TESTCTRL_RESERVE;
    constexpr int JSON_SELFCHECK = SQLITE_TESTCTRL_JSON_SELFCHECK;
    constexpr int OPTIMIZATIONS = SQLITE_TESTCTRL_OPTIMIZATIONS;
    constexpr int ISKEYWORD = SQLITE_TESTCTRL_ISKEYWORD;
    constexpr int GETOPT = SQLITE_TESTCTRL_GETOPT;
    constexpr int SCRATCHMALLOC = SQLITE_TESTCTRL_SCRATCHMALLOC;
    constexpr int INTERNAL_FUNCTIONS = SQLITE_TESTCTRL_INTERNAL_FUNCTIONS;
    constexpr int LOCALTIME_FAULT = SQLITE_TESTCTRL_LOCALTIME_FAULT;
    constexpr int EXPLAIN_STMT = SQLITE_TESTCTRL_EXPLAIN_STMT;
    constexpr int ONCE_RESET_THRESHOLD = SQLITE_TESTCTRL_ONCE_RESET_THRESHOLD;
    constexpr int NEVER_CORRUPT = SQLITE_TESTCTRL_NEVER_CORRUPT;
    constexpr int VDBE_COVERAGE = SQLITE_TESTCTRL_VDBE_COVERAGE;
    constexpr int BYTEORDER = SQLITE_TESTCTRL_BYTEORDER;
    constexpr int ISINIT = SQLITE_TESTCTRL_ISINIT;
    constexpr int SORTER_MMAP = SQLITE_TESTCTRL_SORTER_MMAP;
    constexpr int IMPOSTER = SQLITE_TESTCTRL_IMPOSTER;
    constexpr int PARSER_COVERAGE = SQLITE_TESTCTRL_PARSER_COVERAGE;
    constexpr int RESULT_INTREAL = SQLITE_TESTCTRL_RESULT_INTREAL;
    constexpr int PRNG_SEED = SQLITE_TESTCTRL_PRNG_SEED;
    constexpr int EXTRA_SCHEMA_CHECKS = SQLITE_TESTCTRL_EXTRA_SCHEMA_CHECKS;
    constexpr int SEEK_COUNT = SQLITE_TESTCTRL_SEEK_COUNT;
    constexpr int TRACEFLAGS = SQLITE_TESTCTRL_TRACEFLAGS;
    constexpr int TUNE = SQLITE_TESTCTRL_TUNE;
    constexpr int LOGEST = SQLITE_TESTCTRL_LOGEST;
    constexpr int USELONGDOUBLE = SQLITE_TESTCTRL_USELONGDOUBLE;
    constexpr int ATOF = SQLITE_TESTCTRL_ATOF;
    constexpr int EXPIRE_STMTS = SQLITE_TESTCTRL_EXPIRE_STMTS;
    constexpr int FP_DIGITS = SQLITE_TESTCTRL_FP_DIGITS;
    constexpr int LAST = SQLITE_TESTCTRL_LAST;
}

/** Status Parameters */
export namespace SQLite::STATUS {
    constexpr int MEMORY_USED = SQLITE_STATUS_MEMORY_USED;
    constexpr int PAGECACHE_USED = SQLITE_STATUS_PAGECACHE_USED;
    constexpr int PAGECACHE_OVERFLOW = SQLITE_STATUS_PAGECACHE_OVERFLOW;
    constexpr int SCRATCH_USED = SQLITE_STATUS_SCRATCH_USED;
    constexpr int SCRATCH_OVERFLOW = SQLITE_STATUS_SCRATCH_OVERFLOW;
    constexpr int MALLOC_SIZE = SQLITE_STATUS_MALLOC_SIZE;
    constexpr int PARSER_STACK = SQLITE_STATUS_PARSER_STACK;
    constexpr int PAGECACHE_SIZE = SQLITE_STATUS_PAGECACHE_SIZE;
    constexpr int SCRATCH_SIZE = SQLITE_STATUS_SCRATCH_SIZE;
    constexpr int MALLOC_COUNT = SQLITE_STATUS_MALLOC_COUNT;
}

/** Flags for the xShmLock VFS method */
export namespace SQLite::SHM {
    constexpr int UNLOCK = SQLITE_SHM_UNLOCK;
    constexpr int LOCK = SQLITE_SHM_LOCK;
    constexpr int SHARED = SQLITE_SHM_SHARED;
    constexpr int EXCLUSIVE = SQLITE_SHM_EXCLUSIVE;
}

/** Compile-Time Library Version Numbers */
export namespace SQLite::SCM {
    constexpr auto VERSION = SQLITE_VERSION;
    constexpr auto VERSION_NUMBER = SQLITE_VERSION_NUMBER;
    constexpr auto SOURCE_ID = SQLITE_SOURCE_ID;
    constexpr auto BRANCH = SQLITE_SCM_BRANCH;
    constexpr auto TAGS = SQLITE_SCM_TAGS;
    constexpr auto DATETIME = SQLITE_SCM_DATETIME;
}

/** Prepare flags */
export namespace SQLite::PREPARE {
    constexpr int PERSISTENT = SQLITE_PREPARE_PERSISTENT;
    constexpr int NORMALIZE = SQLITE_PREPARE_NORMALIZE;
    constexpr int NO_VTAB = SQLITE_PREPARE_NO_VTAB;
    constexpr int DONT_LOG = SQLITE_PREPARE_DONT_LOG;
    constexpr int FROM_DDL = SQLITE_PREPARE_FROM_DDL;
}

/** Flags for the `xAccess` VFS method */
export namespace SQLite::ACCESS {
    constexpr int EXISTS = SQLITE_ACCESS_EXISTS;
    constexpr int READWRITE = SQLITE_ACCESS_READWRITE;
    constexpr int READ = SQLITE_ACCESS_READ;
}

/** Virtual Table Constraint Operator Codes */
export namespace SQLite::INDEX_CONSTRAINT {
    constexpr int EQ = SQLITE_INDEX_CONSTRAINT_EQ;
    constexpr int GT = SQLITE_INDEX_CONSTRAINT_GT;
    constexpr int LE = SQLITE_INDEX_CONSTRAINT_LE;
    constexpr int LT = SQLITE_INDEX_CONSTRAINT_LT;
    constexpr int GE = SQLITE_INDEX_CONSTRAINT_GE;
    constexpr int MATCH = SQLITE_INDEX_CONSTRAINT_MATCH;
    constexpr int LIKE = SQLITE_INDEX_CONSTRAINT_LIKE;
    constexpr int GLOB = SQLITE_INDEX_CONSTRAINT_GLOB;
    constexpr int REGEXP = SQLITE_INDEX_CONSTRAINT_REGEXP;
    constexpr int NE = SQLITE_INDEX_CONSTRAINT_NE;
    constexpr int ISNOT = SQLITE_INDEX_CONSTRAINT_ISNOT;
    constexpr int ISNOTNULL = SQLITE_INDEX_CONSTRAINT_ISNOTNULL;
    constexpr int ISNULL = SQLITE_INDEX_CONSTRAINT_ISNULL;
    constexpr int IS = SQLITE_INDEX_CONSTRAINT_IS;
    constexpr int LIMIT = SQLITE_INDEX_CONSTRAINT_LIMIT;
    constexpr int OFFSET = SQLITE_INDEX_CONSTRAINT_OFFSET;
    constexpr int FUNCTION = SQLITE_INDEX_CONSTRAINT_FUNCTION;
}

/** Virtual Table Scan Flags */
export namespace SQLite::INDEX_SCAN {
    constexpr int UNIQUE = SQLITE_INDEX_SCAN_UNIQUE;
    constexpr int HEX = SQLITE_INDEX_SCAN_HEX;
}

export namespace SQLite::CONFIG {
    /** nil */
    constexpr int SINGLETHREAD = SQLITE_CONFIG_SINGLETHREAD;

    /** nil */
    constexpr int MULTITHREAD = SQLITE_CONFIG_MULTITHREAD;

    /** nil */
    constexpr int SERIALIZED = SQLITE_CONFIG_SERIALIZED;

    /** sqlite3_mem_methods* */
    constexpr int MALLOC = SQLITE_CONFIG_MALLOC;

    /** sqlite3_mem_methods* */
    constexpr int GETMALLOC = SQLITE_CONFIG_GETMALLOC;

    /** No longer used */
    constexpr int SCRATCH = SQLITE_CONFIG_SCRATCH;

    /** void*, int sz, int N */
    constexpr int PAGECACHE = SQLITE_CONFIG_PAGECACHE;

    /** void*, int nByte, int min */
    constexpr int HEAP = SQLITE_CONFIG_HEAP;

    /** boolean */
    constexpr int MEMSTATUS = SQLITE_CONFIG_MEMSTATUS;

    /** sqlite3_mutex_methods* */
    constexpr int MUTEX = SQLITE_CONFIG_MUTEX;

    /** sqlite3_mutex_methods* */
    constexpr int GETMUTEX = SQLITE_CONFIG_GETMUTEX;

    /** previously SQLITE_CONFIG_CHUNKALLOC    12 which is now unused. */

    /** int int */
    constexpr int LOOKASIDE = SQLITE_CONFIG_LOOKASIDE;

    /** no-op */
    constexpr int PCACHE = SQLITE_CONFIG_PCACHE;

    /** no-op */
    constexpr int GETPCACHE = SQLITE_CONFIG_GETPCACHE;

    /** xFunc, void* */
    constexpr int LOG = SQLITE_CONFIG_LOG;

    /** int */
    constexpr int URI = SQLITE_CONFIG_URI;

    /** sqlite3_pcache_methods2* */
    constexpr int PCACHE2 = SQLITE_CONFIG_PCACHE2;

    /** sqlite3_pcache_methods2* */
    constexpr int GETPCACHE2 = SQLITE_CONFIG_GETPCACHE2;

    /** int */
    constexpr int COVERING_INDEX_SCAN = SQLITE_CONFIG_COVERING_INDEX_SCAN;

    /** xSqllog, void* */
    constexpr int SQLLOG = SQLITE_CONFIG_SQLLOG;

    /** sqlite3_int64, sqlite3_int64 */
    constexpr int MMAP_SIZE = SQLITE_CONFIG_MMAP_SIZE;

    /** int nByte */
    constexpr int WIN32_HEAPSIZE = SQLITE_CONFIG_WIN32_HEAPSIZE;

    /** int *psz */
    constexpr int PCACHE_HDRSZ = SQLITE_CONFIG_PCACHE_HDRSZ;

    /** unsigned int szPma */
    constexpr int PMASZ = SQLITE_CONFIG_PMASZ;

    /** int nByte */
    constexpr int STMTJRNL_SPILL = SQLITE_CONFIG_STMTJRNL_SPILL;

    /** boolean */
    constexpr int SMALL_MALLOC = SQLITE_CONFIG_SMALL_MALLOC;

    /** int nByte */
    constexpr int SORTERREF_SIZE = SQLITE_CONFIG_SORTERREF_SIZE;

    /** sqlite3_int64 */
    constexpr int MEMDB_MAXSIZE = SQLITE_CONFIG_MEMDB_MAXSIZE;

    /** int* */
    constexpr int ROWID_IN_VIEW = SQLITE_CONFIG_ROWID_IN_VIEW;

}

/** Checkpoint Mode Values */
export namespace SQLite::CHECKPOINT {
    /** Do no work at all */
    constexpr int NOOP = SQLITE_CHECKPOINT_NOOP;

    /** Do as much as possible w/o blocking */
    constexpr int PASSIVE = SQLITE_CHECKPOINT_PASSIVE;

    /** Wait for writers, then checkpoint */
    constexpr int FULL = SQLITE_CHECKPOINT_FULL;

    /** Like FULL but wait for readers */
    constexpr int RESTART = SQLITE_CHECKPOINT_RESTART;

    /** Like RESTART but also truncate WAL */
    constexpr int TRUNCATE = SQLITE_CHECKPOINT_TRUNCATE;
}

/** Database Connection Configuration Options */
export namespace SQLite::DBCONFIG {
    /** const char* */
    constexpr int MAINDBNAME = SQLITE_DBCONFIG_MAINDBNAME;

    /** void* int int */
    constexpr int LOOKASIDE = SQLITE_DBCONFIG_LOOKASIDE;

    /** int int* */
    constexpr int ENABLE_FKEY = SQLITE_DBCONFIG_ENABLE_FKEY;

    /** int int* */
    constexpr int ENABLE_TRIGGER = SQLITE_DBCONFIG_ENABLE_TRIGGER;

    /** int int* */
    constexpr int ENABLE_FTS3_TOKENIZER = SQLITE_DBCONFIG_ENABLE_FTS3_TOKENIZER;

    /** int int* */
    constexpr int ENABLE_LOAD_EXTENSION = SQLITE_DBCONFIG_ENABLE_LOAD_EXTENSION;

    /** int int* */
    constexpr int NO_CKPT_ON_CLOSE = SQLITE_DBCONFIG_NO_CKPT_ON_CLOSE;

    /** int int* */
    constexpr int ENABLE_QPSG = SQLITE_DBCONFIG_ENABLE_QPSG;

    /** int int* */
    constexpr int TRIGGER_EQP = SQLITE_DBCONFIG_TRIGGER_EQP;

    /** int int* */
    constexpr int RESET_DATABASE = SQLITE_DBCONFIG_RESET_DATABASE;

    /** int int* */
    constexpr int DEFENSIVE = SQLITE_DBCONFIG_DEFENSIVE;

    /** int int* */
    constexpr int WRITABLE_SCHEMA = SQLITE_DBCONFIG_WRITABLE_SCHEMA;

    /** int int* */
    constexpr int LEGACY_ALTER_TABLE = SQLITE_DBCONFIG_LEGACY_ALTER_TABLE;

    /** int int* */
    constexpr int DQS_DML = SQLITE_DBCONFIG_DQS_DML;

    /** int int* */
    constexpr int DQS_DDL = SQLITE_DBCONFIG_DQS_DDL;

    /** int int* */
    constexpr int ENABLE_VIEW = SQLITE_DBCONFIG_ENABLE_VIEW;

    /** int int* */
    constexpr int LEGACY_FILE_FORMAT = SQLITE_DBCONFIG_LEGACY_FILE_FORMAT;

    /** int int* */
    constexpr int TRUSTED_SCHEMA = SQLITE_DBCONFIG_TRUSTED_SCHEMA;

    /** int int* */
    constexpr int STMT_SCANSTATUS = SQLITE_DBCONFIG_STMT_SCANSTATUS;

    /** int int* */
    constexpr int REVERSE_SCANORDER = SQLITE_DBCONFIG_REVERSE_SCANORDER;

    /** int int* */
    constexpr int ENABLE_ATTACH_CREATE = SQLITE_DBCONFIG_ENABLE_ATTACH_CREATE;

    /** int int* */
    constexpr int ENABLE_ATTACH_WRITE = SQLITE_DBCONFIG_ENABLE_ATTACH_WRITE;

    /** int int* */
    constexpr int ENABLE_COMMENTS = SQLITE_DBCONFIG_ENABLE_COMMENTS;

    /** int int* */
    constexpr int FP_DIGITS = SQLITE_DBCONFIG_FP_DIGITS;

    /** int int* */
    constexpr int VDBE_TRACE = SQLITE_DBCONFIG_VDBE_TRACE;

    /** Largest DBCONFIG */
    constexpr int MAX = SQLITE_DBCONFIG_MAX;

}

/** Flags for sqlite3_deserialize() */
export namespace SQLite::DESERIALIZE {
    /* Call sqlite3_free() on close */
    constexpr int FREEONCLOSE = SQLITE_DESERIALIZE_FREEONCLOSE;

    /* Resize using sqlite3_realloc64() */
    constexpr int RESIZEABLE = SQLITE_DESERIALIZE_RESIZEABLE;

    /* Database is read-only */
    constexpr int READONLY = SQLITE_DESERIALIZE_READONLY;

}

/** Function Flags */
export namespace SQLite::FUNCTION_FLAG {
    constexpr int DETERMINISTIC = SQLITE_DETERMINISTIC;
    constexpr int DIRECTONLY = SQLITE_DIRECTONLY;
    constexpr int SUBTYPE = SQLITE_SUBTYPE;
    constexpr int INNOCUOUS = SQLITE_INNOCUOUS;
    constexpr int RESULT_SUBTYPE = SQLITE_RESULT_SUBTYPE;
    constexpr int SELFORDER1 = SQLITE_SELFORDER1;
}

/** File Locking Levels */
export namespace SQLite::LOCK {
    /* xUnlock() only */
    constexpr int NONE = SQLITE_LOCK_NONE;

    /* xLock() or xUnlock() */
    constexpr int SHARED = SQLITE_LOCK_SHARED;

    /* xLock() only */
    constexpr int RESERVED = SQLITE_LOCK_RESERVED;

    /* xLock() only */
    constexpr int PENDING = SQLITE_LOCK_PENDING;

    /* xLock() only */
    constexpr int EXCLUSIVE = SQLITE_LOCK_EXCLUSIVE;
}

/** Run-Time Limit Categories */
export namespace SQLite::LIMIT {
    constexpr int LENGTH = SQLITE_LIMIT_LENGTH;
    constexpr int SQL_LENGTH = SQLITE_LIMIT_SQL_LENGTH;
    constexpr int COLUMN = SQLITE_LIMIT_COLUMN;
    constexpr int EXPR_DEPTH = SQLITE_LIMIT_EXPR_DEPTH;
    constexpr int COMPOUND_SELECT = SQLITE_LIMIT_COMPOUND_SELECT;
    constexpr int VDBE_OP = SQLITE_LIMIT_VDBE_OP;
    constexpr int FUNCTION_ARG = SQLITE_LIMIT_FUNCTION_ARG;
    constexpr int ATTACHED = SQLITE_LIMIT_ATTACHED;
    constexpr int LIKE_PATTERN_LENGTH = SQLITE_LIMIT_LIKE_PATTERN_LENGTH;
    constexpr int VARIABLE_NUMBER = SQLITE_LIMIT_VARIABLE_NUMBER;
    constexpr int TRIGGER_DEPTH = SQLITE_LIMIT_TRIGGER_DEPTH;
    constexpr int WORKER_THREADS = SQLITE_LIMIT_WORKER_THREADS;
    constexpr int PARSER_DEPTH = SQLITE_LIMIT_PARSER_DEPTH;
    constexpr int SCHEMA = SQLITE_LIMIT_SCHEMA;
    constexpr int TRIGGER_STEPS = SQLITE_LIMIT_TRIGGER_STEPS;
    constexpr int CTES = SQLITE_LIMIT_CTES;
}
