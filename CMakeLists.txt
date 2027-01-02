project(SQLiteCppWrapper LANGUAGES CXX)

add_library(SQLiteCppWrapper
    src/Database.cpp src/Statement.cpp src/Backup.cpp
    src/Error.cpp src/functions.cpp src/Utils.cpp src/Blob.cpp
)
set(INTERFACE_LIST
    MODULE.cppm
    Database.cppm Statement.cppm Blob.cppm Backup.cppm Error.cppm
    functions.cppm common.cppm
    constants/constants.cppm constants/OPEN.cppm constants/RESCODE.cppm constants/EXRESCODE.cppm
)
list(TRANSFORM INTERFACE_LIST PREPEND interface/)
target_sources(SQLiteCppWrapper PUBLIC
    FILE_SET CXX_MODULES FILES ${INTERFACE_LIST}
)
target_sources(SQLiteCppWrapper PRIVATE
    FILE_SET interface_private TYPE CXX_MODULES
    FILES interface_private/Utils.cppm
)
set_property(TARGET SQLiteCppWrapper PROPERTY CXX_STANDARD 20)
