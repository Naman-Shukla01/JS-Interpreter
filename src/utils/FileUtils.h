#pragma once

#include <string>
#include <optional>

namespace utils {

class FileUtils {
public:
    // Reads a file's content entirely and returns it.
    // Returns std::nullopt if the file cannot be opened.
    static std::optional<std::string> readFile(const std::string& filePath);

    // Reads all content from standard input (stdin) until EOF.
    static std::string readStdin();
};

} // namespace utils
