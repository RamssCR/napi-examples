#pragma once
#include <array>
#include <cstdint>
#include <memory>

namespace ArrayBuffer {
    static constexpr std::array<std::uint8_t, 8> MAGIC_NUMBERS {
        'N', 'A', 'P', 'I', 0x01, 0x00, 0x00, 0x01
    };

    std::unique_ptr<std::uint8_t[]> create_array_buffer(std::uint32_t byte_length);
}