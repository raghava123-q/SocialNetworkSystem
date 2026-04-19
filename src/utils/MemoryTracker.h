#pragma once
#include <cstddef>
#include <string>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")
#else
#include <fstream>
#include <sstream>
#endif

// Peak memory measurement utility
class MemoryTracker {
public:
    // Get current process memory usage in bytes
    static size_t getCurrentMemoryBytes() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
            return pmc.WorkingSetSize;
        }
        return 0;
#else
        std::ifstream status("/proc/self/status");
        std::string line;
        while (std::getline(status, line)) {
            if (line.substr(0, 6) == "VmRSS:") {
                std::istringstream iss(line.substr(6));
                size_t kb;
                iss >> kb;
                return kb * 1024;
            }
        }
        return 0;
#endif
    }

    // Get peak memory usage in bytes
    static size_t getPeakMemoryBytes() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
            return pmc.PeakWorkingSetSize;
        }
        return 0;
#else
        std::ifstream status("/proc/self/status");
        std::string line;
        while (std::getline(status, line)) {
            if (line.substr(0, 7) == "VmPeak:") {
                std::istringstream iss(line.substr(7));
                size_t kb;
                iss >> kb;
                return kb * 1024;
            }
        }
        return 0;
#endif
    }

    // Format bytes to human-readable string
    static std::string formatBytes(size_t bytes) {
        if (bytes < 1024) return std::to_string(bytes) + " B";
        if (bytes < 1024 * 1024) return std::to_string(bytes / 1024) + " KB";
        return std::to_string(bytes / (1024 * 1024)) + " MB";
    }

    // Calculate theoretical memory for a DSU structure
    static size_t theoreticalDSUMemory(int n, bool hasRank, bool hasSize) {
        size_t mem = n * sizeof(int);  // parent array
        if (hasRank) mem += n * sizeof(int);
        if (hasSize) mem += n * sizeof(int);
        return mem;
    }

    void markStart() {
        startMem_ = getCurrentMemoryBytes();
    }

    size_t memoryDelta() const {
        return getCurrentMemoryBytes() - startMem_;
    }

private:
    size_t startMem_ = 0;
};
