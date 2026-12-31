module;

#include <memory>
#include <string>
#include <sqlite3.h>

module SQLiteWrapper;

namespace SQLite {

Backup::Backup(
    const Database &destDb, const char* destName,
    const Database &srcDb, const char* srcName
) {
    _sqliteBackup = sqlite3_backup_init(
        destDb.getSQLiteHandle(), destName, srcDb.getSQLiteHandle(), srcName
    );
    if (_sqliteBackup == nullptr) {
        throw Error("Failed to initialize backup");
    }
}

Backup::~Backup() {
    sqlite3_backup_finish(_sqliteBackup);
}

int Backup::step(const int page) const {
    const auto ret = sqlite3_backup_step(_sqliteBackup, page);
    if (ret != OK && ret != DONE) {
        throw Error("Failed to step backup", ret);
    }
    return ret;
}

int Backup::getRemaining() const {
    return sqlite3_backup_remaining(_sqliteBackup);
}

int Backup::getPageCount() const {
    return sqlite3_backup_pagecount(_sqliteBackup);
}

}
