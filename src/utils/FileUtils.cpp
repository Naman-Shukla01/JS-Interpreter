#include "FileUtils.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace utils {

std::optional<std::string> FileUtils::readFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::string FileUtils::readStdin() {
    std::ostringstream ss;
    ss << std::cin.rdbuf();
    return ss.str();
}

} // namespace utils
