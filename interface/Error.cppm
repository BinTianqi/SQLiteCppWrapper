module;

#include <stdexcept>

#include <sqlite3.h>

export module SQLiteWrapper:error;

namespace SQLite {

/**
 * It may contain a `resCode`
 */
export class Error : public std::runtime_error {
public:
    explicit Error(
        const std::string &msg, const int ret = 0
    );

private:
    int resCode;

    static std::string generateMessage(
        const std::string &baseMessage, const int ret = 0
    );
};

}
