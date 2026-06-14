#pragma once

#include <string>
#include "quickjs.h"

namespace utils {

class Formatter {
public:
    // Formats any JSValue into a human-readable string.
    // If isNested is true, strings are wrapped in quotes, and objects/arrays are printed in inline representation.
    // depth tracks recursion to avoid stack overflow or circular reference loops.
    static std::string format(JSContext* ctx, JSValue val, bool isNested = false, int depth = 0);
};

} // namespace utils
