#include "../src/runtime/Runtime.h"
#include "../src/runtime/Executor.h"
#include "../src/utils/FileUtils.h"
#include <iostream>
#include <string>
#include <vector>
#include <optional>

// Helper to find and read example files from common relative locations
std::optional<std::string> findAndReadExample(const std::string& fileName) {
    // Try multiple possible relative paths depending on where the test binary is run from
    std::vector<std::string> paths = {
        "examples/" + fileName,
        "../examples/" + fileName,
        "../../examples/" + fileName
    };

    for (const auto& path : paths) {
        auto content = utils::FileUtils::readFile(path);
        if (content.has_value()) {
            return content;
        }
    }
    return std::nullopt;
}

bool runExampleTest(const std::string& name, const std::string& file) {
    std::cout << "[RUN] Example: " << name << " (" << file << ")...\n";
    auto codeOpt = findAndReadExample(file);
    if (!codeOpt.has_value()) {
        std::cerr << "  FAIL: Could not locate example file: " << file << "\n";
        return false;
    }

    runtime::Runtime rt;
    bool success = runtime::Executor::execute(rt, codeOpt.value(), file);
    if (success) {
        std::cout << "  [PASS]\n";
    } else {
        std::cout << "  [FAIL]\n";
    }
    return success;
}

int main() {
    std::vector<std::pair<std::string, std::string>> examples = {
        {"Odd/Even Checker", "odd_even.js"},
        {"Triangle Pattern", "triangle.js"},
        {"Armstrong Number", "armstrong.js"},
        {"Array & String Reversal", "reverse.js"},
        {"Palindrome Checker", "palindrome.js"}
    };

    std::cout << "\n=== Running JavaScript Example Tests ===\n";
    int passed = 0;
    int failed = 0;

    for (const auto& ex : examples) {
        if (runExampleTest(ex.first, ex.second)) {
            passed++;
        } else {
            failed++;
        }
    }

    std::cout << "\n=== Example Test Results ===\n";
    std::cout << "Total: " << examples.size() << " | Passed: " << passed << " | Failed: " << failed << "\n";

    return (failed == 0) ? 0 : 1;
}
