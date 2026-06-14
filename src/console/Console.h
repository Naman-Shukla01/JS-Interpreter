#pragma once

#include "quickjs.h"

namespace console {

class Console {
public:
    // Registers the global "console" object with log, warn, and error methods in the context.
    static void registerObject(JSContext* ctx);
};

} // namespace console
