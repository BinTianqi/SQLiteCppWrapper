module;

#include <cstdint>
#include <iostream>
#include <vector>
#include <sqlite3.h>

module SQLiteWrapper;
import :utils;

namespace SQLite {

Blob::~Blob() {
    sqlite3_blob_close(_sqliteBlob);
}

void Blob::read(int offset, void* data, int len) {
    auto ret = sqlite3_blob_read(_sqliteBlob, data, len, offset);
    Utils::checkError(ret, "Failed to read BLOB");
}

void Blob::write(int offset, const void* data, int len) {
    auto ret = sqlite3_blob_write(_sqliteBlob, data, len, offset);
    Utils::checkError(ret, "Failed to write BLOB");
}

void Blob::reopen(int64_t row) {
    auto ret = sqlite3_blob_reopen(_sqliteBlob, row);
    Utils::checkError(ret, "Failed to reopen BLOB");
}

sqlite3_blob* Blob::getSQLiteHandle() {
    return _sqliteBlob;
}

BlobStreamBuf::BlobStreamBuf(sqlite3_blob* blob) {
    if (blob == nullptr) {
        throw Error("Failed to construct BlobStreamBuf: null blob handle passed");
    }
    _sqliteBlob = blob;
    totalBytes = sqlite3_blob_bytes(_sqliteBlob);
}

BlobStreamBuf::int_type BlobStreamBuf::underflow() {
    char result;
    auto ret = sqlite3_blob_read(_sqliteBlob, &result, 1, offset);
    if (ret == SQLite::OK) {
        offset++;
        return traits_type::to_int_type(result);
    } else {
        return traits_type::eof();
    }
}

BlobStreamBuf::int_type BlobStreamBuf::overflow(int_type ch) {
    if (!traits_type::eq_int_type(ch, traits_type::eof())) {
        char byte = traits_type::to_char_type(ch);
        auto ret = sqlite3_blob_write(_sqliteBlob, &byte, 1, offset);
        if (ret == SQLite::OK) {
            offset++;
            return ch;
        } else {
            return traits_type::eof();
        }
    } else {
        return traits_type::not_eof(ch);
    }
}

std::streamsize BlobStreamBuf::xsgetn(char_type* s, std::streamsize count) {
    auto n = std::min<long>(totalBytes - offset, count);
    auto ret = sqlite3_blob_read(_sqliteBlob, s, count, offset);
    if (ret == SQLite::OK) {
        offset += n;
        return n;
    } else {
        return 0;
    }
}

std::streamsize BlobStreamBuf::xsputn(const char_type* s, std::streamsize count) {
    auto n = std::min<long>(totalBytes - offset, count);
    auto ret = sqlite3_blob_write(_sqliteBlob, s, n, offset);
    if (ret == SQLite::OK) {
        offset += n;
        return n;
    } else {
        return 0;
    }
}

BlobStreamBuf::pos_type BlobStreamBuf::seekoff(
    off_type off,
    std::ios_base::seekdir dir,
    std::ios_base::openmode which
) {
    using ib = std::ios_base;
    if (dir == ib::beg) offset = off;
    else if (dir == ib::cur) offset += off;
    else offset = totalBytes + off;
    return offset;
}

BlobStreamBuf::pos_type BlobStreamBuf::seekpos(
    pos_type pos,
    IB::openmode which
) {
    offset = pos;
    return offset;
}

BlobStream::BlobStream(sqlite3_blob* blob) : Blob(blob), streamBuf(blob) {
    rdbuf(&streamBuf);
};

}
