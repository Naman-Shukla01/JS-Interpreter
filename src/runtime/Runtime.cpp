#include "Runtime.h"
#include "../console/Console.h"
#include <utility>

namespace runtime {

Runtime::Runtime() : rt_(nullptr), ctx_(nullptr) {
    rt_ = JS_NewRuntime();
    if (rt_) {
        ctx_ = JS_NewContext(rt_);
        if (ctx_) {
            // Register console implementation
            console::Console::registerObject(ctx_);
        }
    }
}

Runtime::~Runtime() {
    if (ctx_) {
        JS_FreeContext(ctx_);
    }
    if (rt_) {
        JS_FreeRuntime(rt_);
    }
}

Runtime::Runtime(Runtime&& other) noexcept : rt_(other.rt_), ctx_(other.ctx_) {
    other.rt_ = nullptr;
    other.ctx_ = nullptr;
}

Runtime& Runtime::operator=(Runtime&& other) noexcept {
    if (this != &other) {
        if (ctx_) {
            JS_FreeContext(ctx_);
        }
        if (rt_) {
            JS_FreeRuntime(rt_);
        }
        rt_ = other.rt_;
        ctx_ = other.ctx_;
        other.rt_ = nullptr;
        other.ctx_ = nullptr;
    }
    return *this;
}

} // namespace runtime
