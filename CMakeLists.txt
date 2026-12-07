cmake_minimum_required(VERSION 4.3)
project(NodePlayground)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

enable_testing()

option(BUILD_TESTS "Load tests upon CLI parametrization" OFF)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/52eb8108c5bdec04579160ae17225d66034bd723.zip
)

FetchContent_MakeAvailable(googletest)

add_subdirectory(src)

if (BUILD_TESTS)
    add_subdirectory(tests)
endif()