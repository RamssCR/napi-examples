#include "bindings/buffer.hpp"
#include "core/buffer.hpp"
#include <span>

Napi::Value XorBuffer(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Buffer, Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto buffer{info[0].As<Napi::Buffer<std::uint8_t>>()};
    const auto length{buffer.Length()};
    const auto key{static_cast<std::uint8_t>(info[1].As<Napi::Number>().Uint32Value())};

    std::span<const std::uint8_t> data{buffer.Data(), length};
    const auto result{Buffer::xor_buffer(data, key)};

    auto output{Napi::Buffer<std::uint8_t>::New(env, result.size())};
    std::memcpy(output.Data(), result.data(), result.size() * sizeof(std::uint8_t));

    return output;
}