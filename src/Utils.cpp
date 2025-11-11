#include "Utils.h"
#include <sstream>
#include <algorithm>

namespace utils {
    static int currentId = 0;

    int nextId() {
        return ++currentId;
    }

    void setNextIdStart(int value) {
        currentId = value;
    }

    std::string trim(const std::string &s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end = s.find_last_not_of(" \t\r\n");
        return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
    }

    std::vector<std::string> splitCSV(const std::string &line) {
        std::vector<std::string> result;
        std::string field;
        bool inQuotes = false;

        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (c == '"') {
                inQuotes = !inQuotes;
            } else if (c == ',' && !inQuotes) {
                result.push_back(trim(field));
                field.clear();
            } else {
                field.push_back(c);
            }
        }

        result.push_back(trim(field));
        return result;
    }
}
