#include "core/arraybuffer.hpp"

namespace ArrayBuffer {
    std::unique_ptr<std::uint8_t[]> create_array_buffer(const std::uint32_t byte_length) {
        auto buffer{std::make_unique<std::uint8_t[]>(byte_length)};

        for (auto i{0U}; i < byte_length; ++i)
            buffer[i] = static_cast<std::uint8_t>(i & 0xFF);

        return buffer;
    }
}