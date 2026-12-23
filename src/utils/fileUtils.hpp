#pragma once

#include <string>
#include <vector>

namespace fileUtils {
    std::vector<char> readFile(const std::string& filename);
}
