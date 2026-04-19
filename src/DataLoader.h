#pragma once
#include <vector>
#include <string>
#include <utility>

// Fast CSV parser with custom integer parsing
class DataLoader {
public:
    struct Operation {
        char type;  // 'U' for UNION, 'F' for FIND
        int a, b;
    };

    // Load users: single column UserID
    static std::vector<int> loadUsers(const std::string& path);

    // Load edges: two columns UserA,UserB
    static std::vector<std::pair<int,int>> loadEdges(const std::string& path);

    // Load mixed workload: "Operation,UserA,UserB" (UNION/FIND)
    static std::vector<Operation> loadMixedWorkload(const std::string& path);

    // Try multiple paths to find a file
    static std::string findFile(const std::string& filename);

private:
    // Custom fast integer parser (faster than atoi/stoi)
    static inline int fastParseInt(const char*& p) {
        int x = 0;
        while (*p >= '0' && *p <= '9') {
            x = x * 10 + (*p - '0');
            ++p;
        }
        return x;
    }

    // Skip to next field or end of line
    static inline void skipField(const char*& p) {
        while (*p != ',' && *p != '\n' && *p != '\r' && *p != '\0') ++p;
        if (*p == ',') ++p;
    }

    // Skip line ending (\r\n or \n)
    static inline void skipNewline(const char*& p) {
        while (*p == '\r' || *p == '\n') ++p;
    }

    // Check if character is alphabetic (for header detection)
    static inline bool isAlpha(char c) {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }
};
