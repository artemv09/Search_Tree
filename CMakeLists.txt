cmake_minimum_required(VERSION 3.16)
project(Search_Tree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SEARCH_TREE_BUILD_APPS "Build standalone algorithm programs" ON)
option(SEARCH_TREE_BUILD_MIXED_BENCHMARKS "Build mixed workloads with Google Benchmark" OFF)
option(SEARCH_TREE_ENABLE_IWYU "Check includes with IWYU" OFF)

include(CTest)
include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
endif()

if(BUILD_TESTING)
    FetchContent_Declare(googletest
        URL https://codeload.github.com/google/googletest/zip/refs/tags/release-1.12.1
    )
    FetchContent_MakeAvailable(googletest)
endif()

if(SEARCH_TREE_BUILD_MIXED_BENCHMARKS)
    set(BENCHMARK_ENABLE_TESTING OFF)
    set(BENCHMARK_ENABLE_INSTALL OFF)

    FetchContent_Declare(googlebenchmark
        URL https://codeload.github.com/google/benchmark/tar.gz/refs/tags/v1.9.1
    )
    FetchContent_Declare(cli11
        URL https://codeload.github.com/CLIUtils/CLI11/tar.gz/refs/tags/v2.4.2
    )
    FetchContent_MakeAvailable(googlebenchmark cli11)
endif()

if(SEARCH_TREE_ENABLE_IWYU)
    find_program(IWYU_EXECUTABLE include-what-you-use)
    if(NOT IWYU_EXECUTABLE)
        message(FATAL_ERROR "IWYU not found. Install the iwyu package.")
    endif()
    set(CMAKE_CXX_INCLUDE_WHAT_YOU_USE "${IWYU_EXECUTABLE}"
        -Xiwyu "--check_also=${CMAKE_CURRENT_SOURCE_DIR}/include/*"
        -Xiwyu "--check_also=${CMAKE_CURRENT_SOURCE_DIR}/graphiviz/*"
    )
endif()

add_library(search_tree_containers INTERFACE)
target_include_directories(search_tree_containers INTERFACE include graphiviz)
target_compile_features(search_tree_containers INTERFACE cxx_std_20)

add_library(search_tree_input STATIC src/input.cpp)
target_include_directories(search_tree_input PUBLIC include)
target_compile_features(search_tree_input PUBLIC cxx_std_20)

if(SEARCH_TREE_BUILD_APPS)
    add_subdirectory(apps)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests/unit)
endif()

if(SEARCH_TREE_BUILD_MIXED_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
