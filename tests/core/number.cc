#include "core/number.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(Core_NumberImplementation, AllAccumOperationWork) {
    Addon::Accumulator accumulator{};
    EXPECT_EQ(accumulator.get(), 0);

    auto actual{accumulator.add(50)};
    EXPECT_EQ(actual, accumulator.get());

    actual = accumulator.subtract(25);
    EXPECT_EQ(actual, accumulator.get());

    actual = accumulator.multiply(5);
    EXPECT_EQ(actual, accumulator.get());

    actual = accumulator.divide(25);
    EXPECT_EQ(actual, accumulator.get());
    EXPECT_THROW(accumulator.divide(0), std::invalid_argument);
}