



cmake_minimum_required(VERSION 3.16)

project(ARX
    VERSION 1.0.0
    LANGUAGES CXX
)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(ARX_BUILD_TESTS "Build tests" ON)
option(ARX_BUILD_BENCHMARKS "Build benchmarks" ON)
option(ARX_BUILD_EXAMPLES "Build examples" ON)

# Library
add_library(arx
    src/arena.cpp
    src/chunk.cpp
)

target_include_directories(arx
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(arx PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Tests
if(ARX_BUILD_TESTS)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )

    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(arx_tests
        tests/test_arena.cpp
        tests/test_alignment.cpp
        tests/test_checkpoint.cpp
        tests/test_stress.cpp
        tests/test_destructor.cpp
    )

    target_link_libraries(arx_tests
        PRIVATE
            arx
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(arx_tests)

endif()

# Benchmark
if(ARX_BUILD_BENCHMARKS)

    add_executable(arx_benchmark
        benchmarks/benchmark.cpp
    )

    target_link_libraries(arx_benchmark
        PRIVATE arx
    )

endif()
if(ARX_BUILD_EXAMPLES)

    add_executable(arx_demo
        examples/basic_allocation.cpp
    )

    target_link_libraries(arx_demo
        PRIVATE arx
    )

endif()
