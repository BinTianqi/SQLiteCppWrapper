module;

#include <memory>
#include <string>
#include <sqlite3.h>

export module SQLiteWrapper:backup;

import :database;

namespace SQLite {

/**
 * Wrapper of `sqlite3_backup`
 */
export class Backup {
public:
    /**
     * @throws sqlite_error if initialization failed
     */
    Backup(
        const Database &destDb,
        const std::string& destName,
        const Database &srcDb,
        const std::string& srcName
    );

    /**
     * @throws sqlite_error if initialization failed
     */
    Backup(
        const std::unique_ptr<Database> &destDb,
        const std::string& destName,
        const std::unique_ptr<Database> &srcDb,
        const std::string& srcName
    );

    ~Backup();

    /**
     * Wrapper of `sqlite3_backup_step()`
     */
    int step(int page) const;

    /**
     * Wrapper of `sqlite3_backup_remaining()`
     */
    [[nodiscard]] int getRemaining() const;

    /**
     * Wrapper of `sqlite3_backup_pagecount()`
     */
    [[nodiscard]] int getPageCount() const;

    /**
     * Wrapper of `sqlite3_backup_pagecount()`
     */
    void finish();

private:
    sqlite3_backup *handle;
};

}
