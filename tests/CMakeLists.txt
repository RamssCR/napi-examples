cmake_minimum_required(VERSION 4.3)

include(GoogleTest)

add_executable(tests
    core/array.cc
    core/arraybuffer.cc
    core/buffer.cc
    core/callback.cc
    core/number.cc
)

target_link_libraries(tests PRIVATE GTest::gtest_main Core)

gtest_discover_tests(tests)