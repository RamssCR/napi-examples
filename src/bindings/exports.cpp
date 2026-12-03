#include <napi.h>
#include "bindings/array.hpp"
#include "bindings/arraybuffer.hpp"
#include "bindings/async_worker.hpp"
#include "bindings/buffer.hpp"
#include "bindings/number.hpp"
#include "bindings/callback.hpp"

static Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set("createAccumulator", Napi::Function::New<Accumulator>(env));
    exports.Set("createArrayBuffer", Napi::Function::New<CreateArrayBuffer>(env));
    exports.Set("getBufferedCharacters", Napi::Function::New<GetBufferedCharacters>(env));
    exports.Set("xorBuffer", Napi::Function::New<XorBuffer>(env));
    exports.Set("rotate", Napi::Function::New<Rotate>(env));
    exports.Set("reducer", Napi::Function::New<Reducer>(env));
    exports.Set("doubleUp", Napi::Function::New<DoubleUp>(env));

    return exports;
}

NODE_API_MODULE(NODE_GYP_MODULE_NAME, Init);