cmake_minimum_required(VERSION 3.16)
project(dsa_bit_manipulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(smoke_tests tests/smoke_tests.cpp)
target_include_directories(smoke_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if (MSVC)
    target_compile_options(smoke_tests PRIVATE /W4)
else()
    target_compile_options(smoke_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME smoke_tests COMMAND smoke_tests)
