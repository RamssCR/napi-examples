#include "core/callback.hpp"
#include <gtest/gtest.h>

TEST(Core_CallbackImplementation, DoublesUpANumber) {
    constexpr auto expected{8};
    const auto actual{Callback::double_up(4)};

    EXPECT_EQ(actual, expected);
}