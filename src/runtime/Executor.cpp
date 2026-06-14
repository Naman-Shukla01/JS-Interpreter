#include "Executor.h"
#include <iostream>

namespace runtime {

bool Executor::execute(const Runtime& runtime, const std::string& code, const std::string& filename) {
    JSContext* ctx = runtime.getContext();
    if (!ctx) {
        std::cerr << "Error: QuickJS context is not initialized.\n";
        return false;
    }

    JSValue val = JS_Eval(ctx, code.c_str(), code.length(), filename.c_str(), JS_EVAL_TYPE_GLOBAL);
    bool success = true;

    if (JS_IsException(val)) {
        success = false;
        JSValue exception_val = JS_GetException(ctx);

        if (JS_IsObject(exception_val)) {
            JSValue nameVal = JS_GetPropertyStr(ctx, exception_val, "name");
            JSValue msgVal = JS_GetPropertyStr(ctx, exception_val, "message");
            JSValue stackVal = JS_GetPropertyStr(ctx, exception_val, "stack");
            JSValue fileVal = JS_GetPropertyStr(ctx, exception_val, "fileName");
            JSValue lineVal = JS_GetPropertyStr(ctx, exception_val, "lineNumber");

            const char* name_c = JS_ToCString(ctx, nameVal);
            const char* msg_c = JS_ToCString(ctx, msgVal);
            const char* stack_c = JS_ToCString(ctx, stackVal);
            const char* file_c = JS_ToCString(ctx, fileVal);

            std::string name = name_c ? name_c : "Error";
            std::string msg = msg_c ? msg_c : "";
            std::string stack = stack_c ? stack_c : "";
            std::string fileName = file_c ? file_c : "";
            int32_t lineNumber = -1;
            
            if (!JS_IsUndefined(lineVal)) {
                JS_ToInt32(ctx, &lineNumber, lineVal);
            }

            JS_FreeCString(ctx, name_c);
            JS_FreeCString(ctx, msg_c);
            JS_FreeCString(ctx, stack_c);
            JS_FreeCString(ctx, file_c);

            JS_FreeValue(ctx, nameVal);
            JS_FreeValue(ctx, msgVal);
            JS_FreeValue(ctx, stackVal);
            JS_FreeValue(ctx, fileVal);
            JS_FreeValue(ctx, lineVal);

            std::cerr << name;
            if (!msg.empty()) {
                std::cerr << ": " << msg;
            }
            std::cerr << "\n";

            if (!stack.empty()) {
                std::cerr << stack << "\n";
            } else if (!fileName.empty() && lineNumber != -1) {
                std::cerr << "    at " << fileName << ":" << lineNumber << "\n";
            }
        } else {
            const char* err_c = JS_ToCString(ctx, exception_val);
            std::cerr << "Uncaught exception: " << (err_c ? err_c : "") << "\n";
            JS_FreeCString(ctx, err_c);
        }

        JS_FreeValue(ctx, exception_val);
    }

    JS_FreeValue(ctx, val);
    return success;
}

} // namespace runtime
