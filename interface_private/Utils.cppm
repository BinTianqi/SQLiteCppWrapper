module;

#include <optional>
#include <string>

export module SQLiteWrapper:utils;

namespace SQLite::Utils {

std::optional<std::string> getOptionalString(const char* ptr);

std::optional<std::u16string> getOptionalString16(const void* ptr);

/** @throw SQLite::Error with an error message when `code` isn't `SQLite::RC::OK` */
void checkError(int code, const char* msg);

}
