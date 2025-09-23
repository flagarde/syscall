add_library(syscall INTERFACE)
target_include_directories(syscall INTERFACE "${PROJECT_SOURCE_DIR}/include/")

message(STATUS "${PROJECT_SOURCE_DIR}/include")