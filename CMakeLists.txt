project(SQLiteCppWrapper LANGUAGES CXX)

add_library(SQLiteCppWrapper
    src/Database.cpp src/Statement.cpp src/Backup.cpp
    src/Error.cpp src/functions.cpp src/Utils.cpp src/Blob.cpp
)
target_sources(SQLiteCppWrapper PUBLIC
    FILE_SET CXX_MODULES
    FILES interface/MODULE.cppm interface/Database.cppm interface/Statement.cppm
        interface/Backup.cppm interface/Error.cppm interface/functions.cppm
        interface/constants.cppm interface/common.cppm interface/Blob.cppm
)
target_sources(SQLiteCppWrapper PRIVATE
    FILE_SET interface_private TYPE CXX_MODULES
    FILES interface_private/Utils.cppm
)
set_property(TARGET SQLiteCppWrapper PROPERTY CXX_STANDARD 20)
