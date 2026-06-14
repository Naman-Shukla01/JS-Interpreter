#pragma once

#include "Runtime.h"
#include <string>

namespace runtime {

class Executor {
public:
    // Executes JavaScript code string within the provided Runtime context.
    // Returns true on success, and false on compilation/runtime errors.
    // Errors and stack traces are formatted and printed directly to stderr.
    static bool execute(const Runtime& runtime, const std::string& code, const std::string& filename = "input.js");
};

} // namespace runtime
