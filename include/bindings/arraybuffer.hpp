#pragma once
#include <napi.h>

Napi::Value GetBufferedCharacters(const Napi::CallbackInfo& info);

Napi::Value CreateArrayBuffer(const Napi::CallbackInfo& info);