#pragma once
#include <string>
#include <cstddef>

// Abstract base interface for all Union-Find / connectivity structures
// All 8 data structures implement this interface for uniform benchmarking
class IUnionFind {
public:
    virtual ~IUnionFind() = default;

    // Core operations
    virtual void unite(int a, int b) = 0;        // Merge sets containing a and b
    virtual int find(int x) = 0;                  // Find representative of x
    virtual bool connected(int a, int b) = 0;     // Check if a and b are in same set

    // Component analysis
    virtual int componentCount() = 0;             // Number of distinct components
    virtual int componentSize(int x) = 0;         // Size of component containing x

    // Structural metrics
    virtual int maxTreeHeight() = 0;              // Maximum tree height in forest
    virtual double avgTreeHeight() = 0;           // Average tree height across roots

    // Operation counters
    virtual long long parentUpdates() = 0;        // Total parent pointer modifications
    virtual long long pathCompressions() = 0;     // Total path compression operations

    // Memory
    virtual size_t memoryBytes() = 0;             // Estimated memory usage in bytes

    // Lifecycle
    virtual void reset(int n) = 0;                // Reset to n singleton sets (1-indexed)

    // Identification
    virtual std::string name() = 0;               // Human-readable structure name
};
