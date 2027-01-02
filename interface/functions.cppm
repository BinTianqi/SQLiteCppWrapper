module;

#include <cstdint>
#include <vector>
#include <string>
#include <sqlite3.h>

export module SQLiteWrapper:functions;

import :common;

export namespace SQLite {

/** Wrapper of `sqlite3_initialize()` */
void initialize();

/** Wrapper of `sqlite3_shutdown()` */
void shutdown();

/** Wrapper of `sqlite3_os_init()` */
void osInit();

/** Wrapper of `sqlite3_os_end()` */
void osEnd();

/** Wrapper of `sqlite3_config()` */
void config(int option, ...);

using ExtensionEntryPoint = int (*)(
    sqlite3* db,
    char** pzErrMsg,
    const sqlite3_api_routines *pThunk
);

/** Wrapper of `sqlite3_auto_extension()` */
int addAutoExtension(ExtensionEntryPoint function);

/** Wrapper of `sqlite3_reset_auto_extension()` */
void resetAutoExtension();

/** Wrapper of `sqlite3_cancel_auto_extension()` */
int cancelAutoExtension(ExtensionEntryPoint function);

/** Wrapper of `sqlite3_compileoption_used()` */
bool isCompileOptionUsed(const char* name);

/** Wrapper of `sqlite3_compileoption_get()` */
const char* getCompileOption(int index);

/** Wrapper of `sqlite3_compileoption_get()` */
std::vector<const char*> getCompileOptions();

/** Wrapper of `sqlite3_complete()` */
bool isComplete(const char* sql);

/** Wrapper of `sqlite3_complete16()` */
bool isComplete16(const char16_t* sql);

/** Wrapper of `sqlite3_incomplete()` */
int64_t isIncomplete(const char* sql);

/** Wrapper of `sqlite3_errstr()` */
const char* getErrorStr(int code);

/** Wrapper of `sqlite3_libversion()` */
const char* getVersion();

/** Wrapper of `sqlite3_libversion_number()` */
int getVersionNumber();

/** Wrapper of `sqlite3_sourceid()` */
const char* getSourceId();

/** Wrapper of `sqlite3_keyword_count()` */
int getKeywordCount();

/**
 * Wrapper of `sqlite3_keyword_name()`
 * @throw SQLite::Error when `index` is out of range
 */
std::string_view getKeywordName(int index);

/** Get a list of keywords */
std::vector<std::string_view> getKeywords();

/** Wrapper of `sqlite3_keyword_check()` */
bool checkKeyword(std::string_view str);

/** Wrapper of `sqlite3_log()` */
void log(int errCode, const char* format, ...);

/** Wrapper of `sqlite3_soft_heap_limit64()` */
int64_t setSoftHeapLimit(int64_t limit);

/** Wrapper of `sqlite3_hard_heap_limit64()` */
int64_t setHardHeapLimit(int64_t limit);

/** Wrapper of `sqlite3_malloc()` */
void* malloc(int size);

/** Wrapper of `sqlite3_malloc64()` */
void* malloc64(uint64_t size);

/** Wrapper of `sqlite3_realloc()` */
void* realloc(void* ptr, int size);

/** Wrapper of `sqlite3_realloc64()` */
void* realloc64(void* ptr, uint64_t size);

/** Wrapper of `sqlite3_free()` */
void free(void* ptr);

/** Wrapper of `sqlite3_msize()` */
uint64_t msize(void* ptr);

/** Wrapper of `sqlite3_memory_used()` */
uint64_t getMemoryUsed();

/** Wrapper of `sqlite3_memory_highwater()` */
uint64_t getMemoryHighwater(int resetFlag);

/**
 * Wrapper of `sqlite3_release_memory()`
 *
 * It attempts to free specified bytes of heap memory held by the database library
 *
 * @returns the number of bytes actually freed,
 *   which might be more or less than the amount requested.
 *   Zero if SQLite is not compiled with `SQLITE_ENABLE_MEMORY_MANAGEMENT`.
 * @see SQLite::Database::releaseMemory()
 */
int releaseMemory(int bytes);

/**
 * Wrapper of `sqlite3_randomness()`
 */
void generateRandomBytes(int len, void* buf);

/**
 * Wrapper of `sqlite3_randomness()`
 */
void seedPRNG();

/**
 * Wrapper of `sqlite3_status()`
 *
 * @param option SQLite::STATUS
 * @param reset if true, the highest instantaneous value is reset back down to the current value.
 * @see getStatus64()
 * @see SQLite::Database::getStatus()
 */
Status<int> getStatus(int option, bool reset);

/**
 * Wrapper of `sqlite3_status64()`
 *
 * @param option one of `SQLite::STATUS`
 */
Status<int64_t> getStatus64(int option, bool reset);

/**
 * Enable Or Disable Shared Pager Cache
 *
 * Wrapper of `sqlite3_enable_shared_cache()`
 */
void enableSharedCache(bool enabled);

}
