#include "Formatter.h"
#include <iostream>
#include <vector>
#include <sstream>
#include <cstring>

namespace utils {

std::string Formatter::format(JSContext* ctx, JSValue val, bool isNested, int depth) {
    if (JS_IsUndefined(val)) {
        return "undefined";
    }
    if (JS_IsNull(val)) {
        return "null";
    }
    if (JS_IsBool(val)) {
        return JS_ToBool(ctx, val) ? "true" : "false";
    }
    if (JS_IsNumber(val)) {
        const char* c_str = JS_ToCString(ctx, val);
        std::string s = c_str ? c_str : "";
        JS_FreeCString(ctx, c_str);
        return s;
    }
    if (JS_IsString(val)) {
        const char* c_str = JS_ToCString(ctx, val);
        std::string s = c_str ? c_str : "";
        JS_FreeCString(ctx, c_str);
        if (isNested) {
            // Escape single quotes if nested in array/object
            std::string escaped;
            escaped.reserve(s.size() + 2);
            escaped += "'";
            for (char c : s) {
                if (c == '\'') {
                    escaped += "\\'";
                } else if (c == '\n') {
                    escaped += "\\n";
                } else if (c == '\r') {
                    escaped += "\\r";
                } else if (c == '\t') {
                    escaped += "\\t";
                } else {
                    escaped += c;
                }
            }
            escaped += "'";
            return escaped;
        }
        return s;
    }
    if (JS_IsSymbol(val)) {
        const char* c_str = JS_ToCString(ctx, val);
        std::string s = c_str ? c_str : "Symbol()";
        JS_FreeCString(ctx, c_str);
        return s;
    }

    if (JS_IsObject(val)) {
        if (depth > 5) {
            if (JS_IsArray(ctx, val)) {
                return "[Array]";
            }
            return "[Object]";
        }

        // Check if it's a function
        if (JS_IsFunction(ctx, val)) {
            JSValue nameVal = JS_GetPropertyStr(ctx, val, "name");
            const char* name_c = JS_ToCString(ctx, nameVal);
            std::string name = name_c ? name_c : "";
            JS_FreeCString(ctx, name_c);
            JS_FreeValue(ctx, nameVal);

            if (name.empty()) {
                return "[Function (anonymous)]";
            }
            return "[Function: " + name + "]";
        }

        // Check constructor for special objects like Date or RegExp
        std::string ctorNameStr = "";
        JSValue ctor = JS_GetPropertyStr(ctx, val, "constructor");
        if (JS_IsObject(ctor)) {
            JSValue ctorName = JS_GetPropertyStr(ctx, ctor, "name");
            const char* ctor_name_c = JS_ToCString(ctx, ctorName);
            if (ctor_name_c) {
                ctorNameStr = ctor_name_c;
            }
            JS_FreeCString(ctx, ctor_name_c);
            JS_FreeValue(ctx, ctorName);
        }
        JS_FreeValue(ctx, ctor);

        if (ctorNameStr == "Date" || ctorNameStr == "RegExp") {
            const char* c_str = JS_ToCString(ctx, val);
            std::string s = c_str ? c_str : "";
            JS_FreeCString(ctx, c_str);
            return s;
        }

        // Format Array
        if (JS_IsArray(ctx, val)) {
            JSValue lenVal = JS_GetPropertyStr(ctx, val, "length");
            int32_t len = 0;
            JS_ToInt32(ctx, &len, lenVal);
            JS_FreeValue(ctx, lenVal);

            std::ostringstream oss;
            oss << "[";
            if (len > 0) {
                oss << " ";
                for (int32_t i = 0; i < len; ++i) {
                    JSValue elem = JS_GetPropertyUint32(ctx, val, i);
                    oss << format(ctx, elem, true, depth + 1);
                    JS_FreeValue(ctx, elem);
                    if (i < len - 1) {
                        oss << ", ";
                    }
                }
                oss << " ";
            }
            oss << "]";
            return oss.str();
        }

        // Format general Object
        // Get all property names
        JSPropertyEnum* prop_tab = nullptr;
        uint32_t prop_len = 0;
        int flags = JS_GPN_STRING_MASK | JS_GPN_SYMBOL_MASK | JS_GPN_ENUM_ONLY;
        if (JS_GetOwnPropertyNames(ctx, &prop_tab, &prop_len, val, flags) < 0) {
            return "[Object]";
        }

        std::ostringstream oss;
        oss << "{";
        if (prop_len > 0) {
            oss << " ";
            for (uint32_t i = 0; i < prop_len; ++i) {
                JSAtom atom = prop_tab[i].atom;
                JSValue keyVal = JS_AtomToValue(ctx, atom);
                const char* key_c = JS_ToCString(ctx, keyVal);
                std::string key = key_c ? key_c : "";
                JS_FreeCString(ctx, key_c);
                JS_FreeValue(ctx, keyVal);

                JSValue propVal = JS_GetProperty(ctx, val, atom);
                oss << key << ": " << format(ctx, propVal, true, depth + 1);
                JS_FreeValue(ctx, propVal);

                if (i < prop_len - 1) {
                    oss << ", ";
                }
            }
            oss << " ";
        }
        oss << "}";

        // Free property names array
        for (uint32_t i = 0; i < prop_len; ++i) {
            JS_FreeAtom(ctx, prop_tab[i].atom);
        }
        js_free(ctx, prop_tab);

        return oss.str();
    }

    // Default fallback
    const char* fallback_c = JS_ToCString(ctx, val);
    std::string fallback = fallback_c ? fallback_c : "";
    JS_FreeCString(ctx, fallback_c);
    return fallback;
}

} // namespace utils
