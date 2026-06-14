#include "Console.h"
#include "../utils/Formatter.h"
#include <iostream>

namespace console {

static JSValue js_console_log(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv) {
    for (int i = 0; i < argc; ++i) {
        std::cout << utils::Formatter::format(ctx, argv[i], false, 0);
        if (i < argc - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    return JS_UNDEFINED;
}

static JSValue js_console_warn(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv) {
    for (int i = 0; i < argc; ++i) {
        std::cerr << utils::Formatter::format(ctx, argv[i], false, 0);
        if (i < argc - 1) {
            std::cerr << " ";
        }
    }
    std::cerr << std::endl;
    return JS_UNDEFINED;
}

static JSValue js_console_error(JSContext* ctx, JSValueConst this_val, int argc, JSValueConst* argv) {
    for (int i = 0; i < argc; ++i) {
        std::cerr << utils::Formatter::format(ctx, argv[i], false, 0);
        if (i < argc - 1) {
            std::cerr << " ";
        }
    }
    std::cerr << std::endl;
    return JS_UNDEFINED;
}

void Console::registerObject(JSContext* ctx) {
    JSValue global_obj = JS_GetGlobalObject(ctx);
    JSValue console_obj = JS_NewObject(ctx);

    // JS_SetPropertyStr consumes (frees) the value passed to it.
    JS_SetPropertyStr(ctx, console_obj, "log", JS_NewCFunction(ctx, js_console_log, "log", 1));
    JS_SetPropertyStr(ctx, console_obj, "warn", JS_NewCFunction(ctx, js_console_warn, "warn", 1));
    JS_SetPropertyStr(ctx, console_obj, "error", JS_NewCFunction(ctx, js_console_error, "error", 1));

    // JS_SetPropertyStr consumes console_obj, so we don't need to free it.
    JS_SetPropertyStr(ctx, global_obj, "console", console_obj);
    
    // JS_GetGlobalObject returns a new reference, so we must free global_obj.
    JS_FreeValue(ctx, global_obj);
}

} // namespace console
