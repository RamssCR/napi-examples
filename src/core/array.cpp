#include "core/array.hpp"
#include <algorithm>
#include <ranges>

namespace Array {
    namespace views = std::views;

    std::array<int, 4> rotate(std::span<const int> angles, int rotation) {
        const auto transform{angles | views::transform([=](const auto n) {
            return ((n + rotation) % 360 + 360) % 360;
        })};

        std::array<int, 4> result{};
        std::ranges::copy(transform, result.begin());

        return result;
    }
}