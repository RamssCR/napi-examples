#include "bindings/number.hpp"
#include "core/number.hpp"

static Addon::Accumulator accumulator{};

static Napi::Value Add(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto value{info[0].As<Napi::Number>().DoubleValue()};
    const auto result{accumulator.add(value)};

    return Napi::Number::New(env, result);
}

static Napi::Value Subtract(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto value{info[0].As<Napi::Number>().DoubleValue()};
    const auto result{accumulator.subtract(value)};

    return Napi::Number::New(env, result);
}

static Napi::Value Multiply(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto value{info[0].As<Napi::Number>().DoubleValue()};
    const auto result{accumulator.multiply(value)};

    return Napi::Number::New(env, result);
}

static Napi::Value Divide(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "Expected (Number)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto value{info[0].As<Napi::Number>().DoubleValue()};
    double result{};

    try {
        result = accumulator.divide(value);
    } catch (const std::exception& e) {
        Napi::Error::New(env, e.what()).ThrowAsJavaScriptException();
        return env.Null();
    }

    return Napi::Number::New(env, result);
}

static Napi::Value Reset(const Napi::CallbackInfo& info) {
    const auto env{info.Env()};

    accumulator.reset();
    return env.Undefined();
}

static Napi::Value Get(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    const auto result{accumulator.get()};
    return Napi::Number::New(env, result);
}

Napi::Value Accumulator(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    auto functions{Napi::Object::New(env)};

    functions.Set("add", Napi::Function::New<Add>(env));
    functions.Set("subtract", Napi::Function::New<Subtract>(env));
    functions.Set("multiply", Napi::Function::New<Multiply>(env));
    functions.Set("divide", Napi::Function::New<Divide>(env));
    functions.Set("reset", Napi::Function::New<Reset>(env));
    functions.Set("get", Napi::Function::New<Get>(env));

    return functions;
}