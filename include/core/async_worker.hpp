#pragma once
#include <numeric>
#include <concepts>
#include <span>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

namespace AsyncWorkerNapi {
    template <Numeric T>
    T reduce(std::span<T> values) {
        return std::accumulate(values.begin(), values.end(), T{});
    }
}
