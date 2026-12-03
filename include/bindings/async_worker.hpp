#pragma once
#include <napi.h>
#include "core/async_worker.hpp"

Napi::Value Reducer(const Napi::CallbackInfo& info);

template <Numeric T>
class ReducerWorker : public Napi::AsyncWorker {
public:
    ReducerWorker(const Napi::Env& env, T* values, const std::size_t length)
        : AsyncWorker{env, "ReducerWorker"}
        , deferred_{env}
        , values_{values}
        , length_{length} {}

    [[nodiscard]] Napi::Promise GetPromise() const { return deferred_.Promise(); }

protected:
    void Execute() override {
        if (length_ == 0) {
            SetError("TypedArray list is empty");
            return;
        }

        result_ = AsyncWorkerNapi::reduce(std::span{values_, length_});
    }

    void OnOK() override { deferred_.Resolve(Napi::Number::New(Env(), result_)); }

    void OnError(const Napi::Error& error) override { deferred_.Reject(error.Value()); }

private:
    Napi::Promise::Deferred deferred_;
    T* values_{};
    std::size_t length_{};
    T result_{};
};