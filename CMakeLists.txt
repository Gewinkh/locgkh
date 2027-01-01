
cmake_minimum_required(VERSION 3.16)

project(LOCGKH
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(locgkh
    locgkh.c
    src/cmd/cmd_controller.c
    src/core/csv_reader.c
)

target_compile_options(locgkh PRIVATE
    -Wall
    -Wextra
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(locgkh PRIVATE -g)
endif()