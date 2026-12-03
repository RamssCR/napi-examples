#include "bindings/async_worker.hpp"

Napi::Value Reducer(const Napi::CallbackInfo& info) {
    auto env{info.Env()};

    if (info.Length() != 1 || !info[0].IsTypedArray()) {
        Napi::TypeError::New(env, "expected (TypedArray)").ThrowAsJavaScriptException();
        return env.Null();
    }

    if (info[0].As<Napi::TypedArray>().TypedArrayType() != napi_int32_array) {
        Napi::TypeError::New(env, "expected (Int32Array)").ThrowAsJavaScriptException();
        return env.Null();
    }

    const auto js_array{info[0].As<Napi::Int32Array>()};

    auto data{const_cast<int*>(js_array.Data())};
    const auto length{js_array.ElementLength()};

    ReducerWorker<int>* worker{new ReducerWorker{env, data, length}};
    worker->Queue();

    return worker->GetPromise();
}