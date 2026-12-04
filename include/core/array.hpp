#pragma once
#include <array>
#include <span>

namespace Array {
    std::array<int, 4> rotate(std::span<const int> angles, int rotation);
}