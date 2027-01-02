module;

#include <cstdint>
#include <string>
#include <vector>
#include <sqlite3.h>

module SQLiteWrapper;

import :utils;

namespace SQLite {

void initialize() {
    auto ret = sqlite3_initialize();
    Utils::checkError(ret, "Failed to initialize SQLite");
}

void shutdown() {
    auto ret = sqlite3_shutdown();
    Utils::checkError(ret, "Failed to deinitialize SQLite");
}

void osInit() {
    auto ret = sqlite3_os_init();
    Utils::checkError(ret, "Failed to do OS specific initialization of SQLite");
}

void osEnd() {
    auto ret = sqlite3_os_end();
    Utils::checkError(ret, "Failed to do OS specific deinitialization of SQLite");
}

void config(int option, ...) {
    va_list args;
    auto ret = sqlite3_config(option, args);
    Utils::checkError(ret, "Failed to configure SQLite");
}

int addAutoExtension(ExtensionEntryPoint function) {
    return sqlite3_auto_extension(reinterpret_cast<void(*)(void)>(function));
}

void resetAutoExtension() {
    sqlite3_reset_auto_extension();
}

int cancelAutoExtension(ExtensionEntryPoint function) {
    return sqlite3_cancel_auto_extension(reinterpret_cast<void(*)(void)>(function));
}

bool isCompileOptionUsed(const char* name) {
    auto ret = sqlite3_compileoption_used(name);
    return ret != 0;
}

const char* getCompileOption(int index) {
    return sqlite3_compileoption_get(index);
}

std::vector<const char*> getCompileOptions() {
    std::vector<const char*> result;
    int index = 0;
    while (true) {
        auto opt = sqlite3_compileoption_get(index++);
        if (opt == nullptr) {
            break;
        } else {
            result.push_back(opt);
        }
    }
    return result;
}

bool isComplete(const char* sql) {
    return sqlite3_complete(sql) != 0;
}

bool isComplete16(const char16_t* sql) {
    return sqlite3_complete16(sql) != 0;
}

int64_t isIncomplete(const char* sql) {
    return sqlite3_incomplete(sql);
}

const char* getErrorStr(int code) {
    return sqlite3_errstr(code);
}

const char* getVersion() {
    return sqlite3_libversion();
}

int getVersionNumber() {
    return sqlite3_libversion_number();
}

const char* getSourceId() {
    return sqlite3_sourceid();
}

int getKeywordCount() {
    return sqlite3_keyword_count();
}

std::string_view getKeywordName(int index) {
    const char* name;
    int len;
    auto ret = sqlite3_keyword_name(index, &name, &len);
    Utils::checkError(ret, "Failed to retrieve keyword name");
    return {name, static_cast<size_t>(len)};
}

std::vector<std::string_view> getKeywords() {
    std::vector<std::string_view> result;
    auto count = getKeywordCount();
    result.reserve(count);
    for (int i = 0; i < count; i++) {
        result.push_back(getKeywordName(i));
    }
    return result;
}

bool checkKeyword(std::string_view str) {
    auto ret = sqlite3_keyword_check(str.data(), str.length());
    return ret != 0;
}

void log(int errCode, const char* format, ...) {
    va_list args;
    sqlite3_log(errCode, format, args);
}

int64_t setSoftHeapLimit(int64_t limit) {
    return sqlite3_soft_heap_limit64(limit);
}

int64_t setHardHeapLimit(int64_t limit) {
    return sqlite3_hard_heap_limit64(limit);
}

void* malloc(int size) {
    return sqlite3_malloc(size);
}

void* malloc64(uint64_t size) {
    return sqlite3_malloc64(size);
}

void* realloc(void* ptr, int size) {
    return sqlite3_realloc(ptr, size);
}

void* realloc64(void* ptr, uint64_t size) {
    return sqlite3_realloc64(ptr, size);
}

void free(void* ptr) {
    sqlite3_free(ptr);
}

uint64_t msize(void* ptr) {
    return sqlite3_msize(ptr);
}

uint64_t getMemoryUsed() {
    return sqlite3_memory_used();
}

uint64_t getMemoryHighwater(int resetFlag) {
    return sqlite3_memory_highwater(resetFlag);
}

int releaseMemory(int bytes) {
    return sqlite3_release_memory(bytes);
}

void generateRandomBytes(int len, void* buf) {
    sqlite3_randomness(len, buf);
}

void seedPRNG() {
    sqlite3_randomness(0, nullptr);
}

Status<int> getStatus(int option, bool reset) {
    auto result = Status<int>();
    auto ret = sqlite3_status(
        option, &result.value, &result.highwater, reset
    );
    Utils::checkError(ret, "Failed to retrieve status");
    return result;
}

Status<int64_t> getStatus64(int option, bool reset) {
    sqlite3_int64 current, highest;
    auto ret = sqlite3_status64(option, &current, &highest, reset);
    auto result = Status<int64_t>(current, highest);
    Utils::checkError(ret, "Failed to retrieve status");
    return result;
}

void enableSharedCache(bool enabled) {
    auto ret = sqlite3_enable_shared_cache(enabled);
    Utils::checkError(ret, "Failed to enable/disable shared cache");
}

}
