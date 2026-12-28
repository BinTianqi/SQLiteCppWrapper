module;

#include <optional>
#include <string>

module SQLiteWrapper;

import :utils;

namespace SQLite::Utils {

std::optional<std::string> getOptionalString(const char* ptr) {
    if (ptr == nullptr) {
        return {};
    } else {
        return {ptr};
    }
}

std::optional<std::u16string> getOptionalString16(const void* ptr) {
    if (ptr == nullptr) {
        return {};
    } else {
        auto str = static_cast<const char16_t*>(ptr);
        return {str};
    }
}

void checkError(int code, const char* msg) {
    if (code != RC::OK) throw Error(msg, code);
}

}
