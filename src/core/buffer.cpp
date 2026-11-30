#include "core/buffer.hpp"
#include <vector>

namespace Buffer {
    std::vector<std::uint8_t> xor_buffer(std::span<const std::uint8_t> buffer, const std::uint8_t key) {
        std::vector<std::uint8_t> result(buffer.size());

        for (std::size_t i = 0; i < buffer.size(); ++i)
            result[i] = buffer[i] ^ key;

        return result;
    }
}