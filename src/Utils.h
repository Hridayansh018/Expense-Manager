#pragma once
#include <string>
#include <vector>

namespace utils {
    std::vector<std::string> splitCSV(const std::string &line);
    std::string trim(const std::string &s);
    int nextId();
    void setNextIdStart(int value);
}
