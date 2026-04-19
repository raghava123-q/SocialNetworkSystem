#include "DataLoader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <set>
#include <cstring>
#include <algorithm>
#include <filesystem>

std::string DataLoader::findFile(const std::string& filename) {
    // Try multiple paths
    std::vector<std::string> paths = {
        "data/" + filename,
        "../data/" + filename,
        "../" + filename,
        "../../" + filename,
        filename
    };
    for (const auto& p : paths) {
        std::ifstream test(p);
        if (test.good()) return p;
    }
    return filename;  // fallback
}

std::vector<int> DataLoader::loadUsers(const std::string& path) {
    std::string actualPath = findFile(path);
    std::ifstream file(actualPath);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << actualPath << std::endl;
        return {};
    }

    // Read entire file into memory
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    std::vector<int> users;
    users.reserve(100001);

    const char* p = content.c_str();

    // Skip header if first character is alphabetic
    if (isAlpha(*p)) {
        while (*p && *p != '\n') ++p;
        skipNewline(p);
    }

    while (*p) {
        if (*p >= '0' && *p <= '9') {
            int id = fastParseInt(p);
            if (id >= 1 && id <= 100000) {
                users.push_back(id);
            }
        }
        skipNewline(p);
        while (*p && *p != '\n' && *p != '\r' && !(*p >= '0' && *p <= '9')) ++p;
    }

    std::cout << "  Loaded " << users.size() << " users from " << actualPath << std::endl;
    return users;
}

std::vector<std::pair<int,int>> DataLoader::loadEdges(const std::string& path) {
    std::string actualPath = findFile(path);
    std::ifstream file(actualPath);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << actualPath << std::endl;
        return {};
    }

    // Read entire file into memory for fast parsing
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    std::vector<std::pair<int,int>> edges;
    edges.reserve(300001);

    const char* p = content.c_str();
    int lineCount = 0;
    int duplicates = 0;

    // Skip header if present
    if (isAlpha(*p)) {
        while (*p && *p != '\n') ++p;
        skipNewline(p);
    }

    while (*p) {
        if (*p >= '0' && *p <= '9') {
            int a = fastParseInt(p);
            if (*p == ',') ++p;
            int b = fastParseInt(p);

            if (a >= 1 && a <= 100000 && b >= 1 && b <= 100000 && a != b) {
                edges.emplace_back(a, b);
            }
            lineCount++;
        }
        // Skip to next line
        while (*p && *p != '\n') ++p;
        skipNewline(p);
    }

    std::cout << "  Loaded " << edges.size() << " edges from " << actualPath
              << " (" << lineCount << " lines parsed)" << std::endl;
    return edges;
}

std::vector<DataLoader::Operation> DataLoader::loadMixedWorkload(const std::string& path) {
    std::string actualPath = findFile(path);
    std::ifstream file(actualPath);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot open " << actualPath << std::endl;
        return {};
    }

    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();

    std::vector<Operation> ops;
    ops.reserve(300001);

    const char* p = content.c_str();
    int unionCount = 0, findCount = 0;

    // Skip header
    if (isAlpha(*p)) {
        while (*p && *p != '\n') ++p;
        skipNewline(p);
    }

    while (*p) {
        Operation op;

        // Parse operation type
        if (*p == 'U' || *p == 'u') {
            op.type = 'U';
            while (*p && *p != ',') ++p;
            if (*p == ',') ++p;
            unionCount++;
        } else if (*p == 'F' || *p == 'f') {
            op.type = 'F';
            while (*p && *p != ',') ++p;
            if (*p == ',') ++p;
            findCount++;
        } else {
            // Skip unknown line
            while (*p && *p != '\n') ++p;
            skipNewline(p);
            continue;
        }

        // Parse UserA
        op.a = fastParseInt(p);
        if (*p == ',') ++p;

        // Parse UserB
        op.b = fastParseInt(p);

        if (op.a >= 1 && op.a <= 100000 && op.b >= 1 && op.b <= 100000) {
            ops.push_back(op);
        }

        // Skip to next line
        while (*p && *p != '\n') ++p;
        skipNewline(p);
    }

    std::cout << "  Loaded " << ops.size() << " operations (" << unionCount << " UNION, "
              << findCount << " FIND) from " << actualPath << std::endl;
    return ops;
}
