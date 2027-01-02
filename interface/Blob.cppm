module;

#include <cstdint>
#include <iostream>
#include <span>
#include <sqlite3.h>

export module SQLiteWrapper:blob;

namespace SQLite {

/**
 * Wrapper of `sqlite_blob`
 */
export class Blob {
public:
    /** Use `SQLite::Database::openBlob()` to create a `Blob` object */
    Blob(sqlite3_blob* blob) : _sqliteBlob(blob) {};

    Blob(Blob&) = delete("Copying an SQLite::Blob is not allowed");

    virtual ~Blob();

    /**
     * Wrapper of `sqlite3_blob_read()`
     */
    void read(int offset, void* data, int len);

    /**
     * Wrapper of `sqlite3_blob_read()`
     *
     * @param data [out] a buffer where data will be written to.
     */
    template<typename T>
    void read(int offset, std::span<T> data) {
        read(offset, data.data(), data.size_bytes());
    }

    /**
     * Wrapper of `sqlite3_blob_write()`
     */
    void write(int offset, const void* data, int len);

    /**
     * Wrapper of `sqlite3_blob_write()`
     */
    template<typename T>
    void write(int offset, std::span<T> data) {
        write(offset, data.data(), data.size_bytes());
    }

    /**
     * Move a BLOB Handle to a New Row
     */
    void reopen(int64_t row);

    /** Gets the internal `sqlite3_blob` handle */
    sqlite3_blob* getSQLiteHandle();

private:
    sqlite3_blob* _sqliteBlob;
};

class BlobStreamBuf : public std::streambuf {
public:
    BlobStreamBuf(sqlite3_blob* blob);

protected:
    using IB = std::ios_base;

    int_type underflow() override;

    int_type overflow(int_type ch = traits_type::eof()) override;

    std::streamsize xsgetn(char_type* s, std::streamsize count) override;

    std::streamsize xsputn(const char_type* s, std::streamsize count) override;

    pos_type seekoff(
        off_type off,
        IB::seekdir dir,
        IB::openmode which = IB::in | IB::out
    ) override;

    pos_type seekpos(
        pos_type pos,
        IB::openmode which = IB::in | IB::out
    ) override;
    
private:
    sqlite3_blob* _sqliteBlob;
    int totalBytes;
    int offset = 0;
};

export class BlobStream : public Blob, public std::iostream {
public:
    BlobStream(sqlite3_blob* blob);

private:
    BlobStreamBuf streamBuf;
};

}
