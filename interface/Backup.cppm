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
        const char* destName,
        const Database &srcDb,
        const char* srcName
    );

    Backup(Backup&) = delete("Copying an SQLite::Backup is not allowed");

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
     * Gets the internal `sqlite3_backup` handle
     */
    [[nodiscard]] sqlite3_backup* getSQLiteHandle();

private:
    sqlite3_backup *_sqliteBackup;
};

}
