#include "bindings/array.hpp"
#include <array>
#include <cstdint>

Napi::Value Rotate(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() < 2 || !info[0].IsArray() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Array<number>, Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto array{info[0].As<Napi::Array>()};
    const auto length{array.Length()};
    const auto rotation{info[1].As<Napi::Number>().Int32Value()};

    std::array<int, 4> angles{};

    for (auto i = 0; i < length; i++) {
        const auto angle{array[i]};

        if (!angle.IsNumber()) {
            Napi::TypeError::New(env, "Expected array of numbers").ThrowAsJavaScriptException();
            return env.Null();
        }

        angles[i] = angle.As<Napi::Number>().Int32Value();
    }

    const auto result{Array::rotate(angles, rotation)};
    auto output{Napi::Array::New(env, result.size())};

    for (std::uint32_t i{0}; i < result.size(); ++i)
        output.Set(i, Napi::Number::New(env, result[i]));

    return output;
}