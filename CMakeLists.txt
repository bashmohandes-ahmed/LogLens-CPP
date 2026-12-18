cmake_minimum_required(VERSION 3.20)
project(LogLens VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LOGLENS_BUILD_TESTS "Build LogLens tests" ON)

add_library(loglens_core
    src/log_entry.cpp
    src/log_parser.cpp
    src/analyzer.cpp
    src/exporter.cpp
)
target_include_directories(loglens_core PUBLIC include)
if(MSVC)
    target_compile_options(loglens_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(loglens_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(loglens src/main.cpp)
target_link_libraries(loglens PRIVATE loglens_core)

if(LOGLENS_BUILD_TESTS)
    enable_testing()
    add_executable(loglens_tests tests/test_main.cpp)
    target_link_libraries(loglens_tests PRIVATE loglens_core)
    add_test(NAME LogLensTests COMMAND loglens_tests)
endif()
