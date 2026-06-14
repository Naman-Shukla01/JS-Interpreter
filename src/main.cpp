#include "runtime/Runtime.h"
#include "runtime/Executor.h"
#include "utils/FileUtils.h"
#include <iostream>
#include <string>

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " [file_path]\n\n";
    std::cout << "Arguments:\n";
    std::cout << "  file_path   Path to the JavaScript file to execute. If omitted,\n";
    std::cout << "              reads and executes JavaScript code from standard input (stdin).\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << progName << " script.js          Run a script file\n";
    std::cout << "  echo \"console.log('hello');\" | " << progName << "    Run from stdin\n";
}

int main(int argc, char* argv[]) {
    std::string jsCode;
    std::string filename = "input.js";

    if (argc > 1) {
        std::string arg1 = argv[1];
        if (arg1 == "--help" || arg1 == "-h") {
            printUsage(argv[0]);
            return 0;
        }

        // Try reading from the specified file path
        filename = arg1;
        auto fileContent = utils::FileUtils::readFile(filename);
        if (!fileContent.has_value()) {
            std::cerr << "Error: Could not read file '" << filename << "'\n";
            return 1;
        }
        jsCode = std::move(fileContent.value());
    } else {
        // Read code from stdin
        jsCode = utils::FileUtils::readStdin();
    }

    // Initialize the JS runtime environment
    runtime::Runtime jsRuntime;
    
    // Execute the code
    bool success = runtime::Executor::execute(jsRuntime, jsCode, filename);

    return success ? 0 : 1;
}
