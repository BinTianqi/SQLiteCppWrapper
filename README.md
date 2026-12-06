# SQLite CPP wrapper

A C++ wrapper of [SQLite](https://sqlite.org/).

## Features

- **RAII**: It will automatically release resources on object destruction.
- **Independent**: It does not carry SQLite library. You can provide SQLite3 dependency in any way you prefer.
- **Simple**: It's just a wrapper of SQLite, and it doesn't add extra mechanisms, like mutexes.
- **Error throwing**: It will throw an error when misused, or SQLite API returns an error, to prevent undefined behavior.

## Using the library

### Add the library

#### Git submodule

```shell
cd your_project
git submodule add --depth=1 https://github.com/BinTianqi/SQLiteCppWrapper.git third_party/SQLiteCppWrapper
```

In your `CMakeLists.txt`:

```cmake
add_subdirectory(third_party/SQLiteCppWrapper)
```

### Provide SQLite library

This wrapper doesn't carry a SQLite library, so you have to provide one.

#### CMake FindSQLite3

It works if you have SQLite installed on your system.

```cmake
find_package(SQLite3 REQUIRED)
if(NOT TARGET SQLite3::SQLite3) # CMake < 4.3
    add_library(SQLite3::SQLite3 ALIAS SQLite::SQLite3)
endif()
```

See CMake's [FindSQLite3](https://cmake.org/cmake/help/latest/module/FindSQLite3.html) docs.

#### sqlite_cmake

[sqlite_cmake](https://github.com/BinTianqi/sqlite_cmake) is a CMake script that downloads [SQLite Amalgamation](https://sqlite.org/amalgamation.html) and exposes it as a CMake target.

### Use it in your code

```cpp
#include <SQLiteWrapper.hpp>

int main() {
    auto db = SQLiteDatabase("data.db");
    auto stmt = db.prepare("CREATE TABLE schema_version");
    stmt.step();
    // resources will be released automatically
}
```

You can create you own database class derived from `SQLiteDatabase`

```cpp
class MyDatabase : public SQLiteDatabase {
public:
    MyDatabase(const std::filesystem::path &dbPath) : SQLiteDatabase(dbPath);
};
```

For a full list of APIs, see the header files in [include/header](./include/header/).

#### C++20 modules

```cpp
import SQLiteWrapper;
```

Note: You have to add the following if you want to use SQLite's macros, like `SQLITE_OK`.

```cpp
#include <sqlite3.h>
```
