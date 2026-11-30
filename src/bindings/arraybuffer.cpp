#include "bindings/arraybuffer.hpp"
#include "core/arraybuffer.hpp"
#include <memory>

Napi::Value GetBufferedCharacters(const Napi::CallbackInfo& info) {
    const auto env{info.Env()};

    auto* data{const_cast<std::uint8_t*>(ArrayBuffer::MAGIC_NUMBERS.data())};
    constexpr std::size_t size{ArrayBuffer::MAGIC_NUMBERS.size() * sizeof(std::uint8_t)};

    auto buffer{Napi::ArrayBuffer::New(env, data, size)};
    return buffer;
}

Napi::Value CreateArrayBuffer(const Napi::CallbackInfo& info) {
    const auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto byte_length{info[0].As<Napi::Number>().Uint32Value()};

    auto result{ArrayBuffer::create_array_buffer(byte_length)};

    void* data{result.get()};
    auto* raw{result.release()};

    return Napi::ArrayBuffer::New(
        env,
        data,
        byte_length,
        [](Napi::Env, void*, void* hint) {
            std::unique_ptr<std::uint8_t[]> buffer{static_cast<std::uint8_t*>(hint)};
        },
        raw
    );
}