cmake_minimum_required(VERSION 3.16)
project(TrieStudyRepository LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(smoke_tests tests/smoke_tests.cpp)
target_include_directories(smoke_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/solutions")

if (MSVC)
    target_compile_options(smoke_tests PRIVATE /W4)
else()
    target_compile_options(smoke_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME trie_repository_smoke_tests COMMAND smoke_tests)
