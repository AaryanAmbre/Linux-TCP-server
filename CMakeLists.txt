
cmake_minimum_required(VERSION 3.20)

project(Aegis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Thread Pool Library
add_library(aegis_concurrency
    src/thread_pool.cpp
)

target_include_directories(aegis_concurrency
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(aegis_concurrency
    PUBLIC
        Threads::Threads
)

# Main Executable
add_executable(aegis
    src/thread_pool.cpp
    practice/std_function.cpp
)

target_link_libraries(aegis
    PRIVATE
        aegis_concurrency
)

# Compiler Warnings
target_compile_options(aegis_concurrency PRIVATE
    -Wall -Wextra -Wpedantic
)

target_compile_options(aegis PRIVATE
    -Wall -Wextra -Wpedantic
)
