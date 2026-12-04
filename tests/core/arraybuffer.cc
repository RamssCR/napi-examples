#include "core/arraybuffer.hpp"
#include <cstdint>
#include <gtest/gtest.h>

TEST(Core_ArrayBufferImplementation, CreatesAUint8BufferWithAGivenLength) {
    constexpr std::uint32_t length{10};

    const auto actual{ArrayBuffer::create_array_buffer(length)};
    const auto data{actual.get()};

    EXPECT_EQ(data[0], 0);
    EXPECT_EQ(data[9], 9);
}