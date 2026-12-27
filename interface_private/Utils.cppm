module;

#include <optional>
#include <string>

export module SQLiteWrapper:utils;

namespace SQLite::Utils {

std::optional<std::string> getOptionalString(const char* ptr);

std::optional<std::u16string> getOptionalString16(const void* ptr);

}
