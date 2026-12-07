
cmake_minimum_required(VERSION 3.20)

project(Aegis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Thread Pool Library
add_library(aegis_concurrency
    INTERFACE
)

target_include_directories(aegis_concurrency
    INTERFACE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(aegis_concurrency
    INTERFACE
        Threads::Threads
)

# Main Executable
add_executable(aegis
    # src/thread_pool.cpp
    src/main.cpp
    # practice/std_function.cpp
)

target_link_libraries(aegis
    PRIVATE
        aegis_concurrency
)

# Compiler Warnings
target_compile_options(aegis_concurrency INTERFACE
    -Wall -Wextra -Wpedantic
)

target_compile_options(aegis PRIVATE
    -Wall -Wextra -Wpedantic
)
