#include "core/array.hpp"
#include <array>
#include <gtest/gtest.h>

TEST(Core_ArrayImplementation, RotatesATupleOfFourNumbersUsingACArray) {
    constexpr int input[]{10, 20, 30, 40};
    constexpr auto rotation{40};

    constexpr std::array expected{50, 60, 70, 80};
    const auto actual{Array::rotate(input, rotation)};

    EXPECT_EQ(expected, actual);
}

TEST(Core_ArrayImplementation, RotatesATupleOfTwoNumbersUsingACppArray) {
    constexpr std::array input{55, 132, 198, 264};
    constexpr auto rotation{29};

    constexpr std::array expected{84, 161, 227, 293};
    const auto actual{Array::rotate(input, rotation)};

    EXPECT_EQ(expected, actual);
}

TEST(Core_ArrayImplementation, ElementsPast360WrapAroundToZeroOnwards) {
    constexpr std::array input{350, 355, 358, 359};
    constexpr auto rotation{10};

    constexpr std::array expected{0, 5, 8, 9};
    const auto actual{Array::rotate(input, rotation)};

    EXPECT_EQ(expected, actual);
}

TEST(Core_ArrayImplementation, ElementsPastZeroWrapAroundTo360Backwards) {
    constexpr std::array input{0, 5, 8, 9};
    constexpr auto rotation{-10};

    constexpr std::array expected{350, 355, 358, 359};
    const auto actual{Array::rotate(input, rotation)};

    EXPECT_EQ(expected, actual);
}