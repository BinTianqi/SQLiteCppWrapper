project(sqlite_cpp_wrapper LANGUAGES CXX)

file(GLOB_RECURSE SRCS ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)
add_library(sqlite_cpp_wrapper ${SRCS})
target_include_directories(sqlite_cpp_wrapper PUBLIC include/header)
target_sources(sqlite_cpp_wrapper PUBLIC
    FILE_SET cppm TYPE CXX_MODULES FILES include/module_interface/SQLiteWrapper.cppm
)
set_property(TARGET sqlite_cpp_wrapper PROPERTY CXX_STANDARD 20)
