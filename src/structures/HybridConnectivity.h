#pragma once
#include "IUnionFind.h"
#include "../utils/BloomFilter.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <map>

// HybridConnectivity — Novel contribution: DSU + Bloom Filter + Query Cache
// Achieves near-O(1) amortized for repeated queries in social network workloads
//
// Architecture:
//   Layer 1: Core connectivity engine (OptimizedDSU with rank + path halving)
//   Layer 2: Probabilistic pre-filter (Bloom Filter - 2MB, k=7)
//   Layer 3: Exact query cache (hash map of recent results)
//   Layer 4: Frequency tracking (hot-pair detection)
//   Layer 5: Component metadata index (size → root mapping)
class HybridConnectivity : public IUnionFind {
public:
    HybridConnectivity() : n_(0), numComponents_(0), parentUpdates_(0), pathComps_(0),
                           cacheHits_(0), cacheMisses_(0), bloomTrueNegatives_(0),
                           bloomFalsePositives_(0), totalQueries_(0), generation_(0) {}
    explicit HybridConnectivity(int n) { reset(n); }

    void unite(int a, int b) override;
    int find(int x) override;
    bool connected(int a, int b) override;
    int componentCount() override;
    int componentSize(int x) override;
    int maxTreeHeight() override;
    double avgTreeHeight() override;
    long long parentUpdates() override;
    long long pathCompressions() override;
    size_t memoryBytes() override;
    void reset(int n) override;
    std::string name() override;

    // Hybrid-specific statistics
    double cacheHitRate() const;
    long long cacheHitCount() const { return cacheHits_; }
    long long cacheMissCount() const { return cacheMisses_; }
    long long bloomTrueNegativeCount() const { return bloomTrueNegatives_; }
    long long bloomFalsePositiveCount() const { return bloomFalsePositives_; }
    long long totalQueryCount() const { return totalQueries_; }
    long long dsuCallsSaved() const { return cacheHits_ + bloomTrueNegatives_; }
    double speedupVsPlainDSU() const;

private:
    // Cantor pairing key: encode pair (min(a,b), max(a,b))
    static uint64_t makeKey(int a, int b) {
        int lo = std::min(a, b);
        int hi = std::max(a, b);
        return (static_cast<uint64_t>(lo) << 32) | static_cast<uint64_t>(hi);
    }

    void invalidateCache();
    int computeHeight(int root) const;

    // Layer 1: Core DSU
    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
    long long pathComps_;

    // Layer 2: Bloom Filter
    BloomFilter bloom_;

    // Layer 3: Exact query cache
    std::unordered_map<uint64_t, bool> cache_;
    static constexpr size_t MAX_CACHE_SIZE = 50000;

    // Layer 4: Frequency tracking
    std::unordered_map<uint64_t, int> queryFreq_;

    // Layer 5: Component metadata
    std::map<int, std::vector<int>> sizeIndex_;

    // Statistics
    long long cacheHits_;
    long long cacheMisses_;
    long long bloomTrueNegatives_;
    long long bloomFalsePositives_;
    long long totalQueries_;

    // Generation counter for cache invalidation
    int generation_;
    std::unordered_map<int, int> rootGeneration_;
};
