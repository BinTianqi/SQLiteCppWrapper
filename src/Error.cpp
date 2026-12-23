module;

#include <stdexcept>
#include <sqlite3.h>

module SQLiteWrapper;

sqlite_error::sqlite_error(
    const std::string &msg, const int ret
) : std::runtime_error(generateMessage(msg, ret)), resCode(ret) {}

std::string sqlite_error::generateMessage(const std::string &baseMessage, const int ret) {
    if (ret == 0) return baseMessage;
    return baseMessage + ": " + sqlite3_errstr(ret);
}
