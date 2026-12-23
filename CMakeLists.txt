project(SQLiteCppWrapper LANGUAGES CXX)

add_library(SQLiteCppWrapper
    src/Database.cpp src/Statement.cpp src/Backup.cpp src/Error.cpp
)
target_sources(SQLiteCppWrapper PUBLIC
    FILE_SET CXX_MODULES
    FILES interface/MODULE.cppm interface/Database.cppm interface/Statement.cppm
        interface/Backup.cppm interface/Error.cppm
)
set_property(TARGET SQLiteCppWrapper PROPERTY CXX_STANDARD 20)
