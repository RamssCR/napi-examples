#include "bindings/callback.hpp"
#include "core/callback.hpp"

void DoubleUp(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 2 || !info[0].IsNumber() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (number, (number) => void)").ThrowAsJavaScriptException();
        return;
    }

    const auto value{info[0].As<Napi::Number>().Int32Value()};
    auto doubler{info[1].As<Napi::Function>()};

    const auto result{Callback::double_up(value)};

    doubler.Call(env.Global(), { Napi::Number::New(env, result) });
}
