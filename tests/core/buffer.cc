#include "core/buffer.hpp"
#include <array>
#include <cstdint>
#include <gtest/gtest.h>
#include <vector>

TEST(Core_BufferImplementation, XorsABufferWithAGivenKeyBackAndForth) {
    constexpr std::uint8_t key{123};
    constexpr std::array<std::uint8_t, 4> values{'A', 'B', 'A', '\0'};

    std::vector<std::uint8_t> expected{58, 57, 58, 123};
    const auto actual{Buffer::xor_buffer(values, key)};

    EXPECT_EQ(actual, expected);

    const auto new_result{Buffer::xor_buffer(actual, key)};
    expected = {'A', 'B', 'A', '\0'};

    EXPECT_EQ(new_result, expected);
}