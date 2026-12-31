module;

#include <memory>
#include <string>
#include <sqlite3.h>

module SQLiteWrapper;

namespace SQLite {

Backup::Backup(
    const Database &destDb, const std::string& destName,
    const Database &srcDb, const std::string& srcName
) {
    handle = sqlite3_backup_init(
        destDb.getSQLiteHandle(), destName.c_str(), srcDb.getSQLiteHandle(), srcName.c_str()
    );
    if (handle == nullptr) {
        throw Error("Failed to initialize backup");
    }
}

Backup::Backup(
    const std::unique_ptr<Database> &destDb,
    const std::string& destName,
    const std::unique_ptr<Database> &srcDb,
    const std::string& srcName
) {
    handle = sqlite3_backup_init(
        destDb->getSQLiteHandle(), destName.data(), srcDb->getSQLiteHandle(), srcName.data()
    );
    if (handle == nullptr) {
        throw Error("Failed to initialize backup");
    }
}

Backup::~Backup() {
    finish();
}

int Backup::step(const int page) const {
    const auto ret = sqlite3_backup_step(handle, page);
    if (ret != OK && ret != DONE) {
        throw Error("Failed to step backup", ret);
    }
    return ret;
}

int Backup::getRemaining() const {
    return sqlite3_backup_remaining(handle);
}

int Backup::getPageCount() const {
    return sqlite3_backup_pagecount(handle);
}

void Backup::finish() {
    if (handle != nullptr) {
        const auto ret = sqlite3_backup_finish(handle);
        if (ret != OK) {
            throw Error("Failed to finish backup", ret);
        }
        handle = nullptr;
    }
}

}
