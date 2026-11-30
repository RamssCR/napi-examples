#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace Buffer {
    std::vector<std::uint8_t> xor_buffer(std::span<const std::uint8_t> buffer, std::uint8_t key);
}