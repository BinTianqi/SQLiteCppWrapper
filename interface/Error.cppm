module;

#include <stdexcept>

#include <sqlite3.h>

export module SQLiteWrapper:error;

/**
 * It may contain a `resCode`
 */
export class sqlite_error : public std::runtime_error {
public:
    explicit sqlite_error(
        const std::string &msg, const int ret = 0
    );

private:
    int resCode;

    static std::string generateMessage(
        const std::string &baseMessage, const int ret = 0
    );
};
