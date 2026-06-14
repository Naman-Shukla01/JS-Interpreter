#pragma once

#include "quickjs.h"

namespace runtime {

class Runtime {
public:
    Runtime();
    ~Runtime();

    // Disable copy
    Runtime(const Runtime&) = delete;
    Runtime& operator=(const Runtime&) = delete;

    // Enable move
    Runtime(Runtime&& other) noexcept;
    Runtime& operator=(Runtime&& other) noexcept;

    JSContext* getContext() const { return ctx_; }
    JSRuntime* getRuntime() const { return rt_; }

private:
    JSRuntime* rt_;
    JSContext* ctx_;
};

} // namespace runtime
