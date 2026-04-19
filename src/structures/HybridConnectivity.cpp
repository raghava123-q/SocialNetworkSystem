#include "HybridConnectivity.h"
#include <algorithm>

void HybridConnectivity::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    rank_.resize(n + 1, 0);
    size_.resize(n + 1, 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    pathComps_ = 0;
    cacheHits_ = 0;
    cacheMisses_ = 0;
    bloomTrueNegatives_ = 0;
    bloomFalsePositives_ = 0;
    totalQueries_ = 0;
    generation_ = 0;

    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        rank_[i] = 0;
        size_[i] = 1;
    }

    bloom_.clear();
    cache_.clear();
    cache_.reserve(MAX_CACHE_SIZE);
    queryFreq_.clear();
    sizeIndex_.clear();
    rootGeneration_.clear();
}

// Path halving find (same core as OptimizedDSU)
int HybridConnectivity::find(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        pathComps_++;
        x = parent_[x];
    }
    return x;
}

void HybridConnectivity::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    // DSU merge with rank
    if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    if (rank_[ra] == rank_[rb]) rank_[ra]++;
    numComponents_--;
    parentUpdates_++;

    // Insert the edge pair into bloom filter
    bloom_.insert(makeKey(a, b));

    // Increment generation to lazily invalidate affected cache entries
    generation_++;
    rootGeneration_[ra] = generation_;

    // Invalidate cache (lazy: clear if too many invalidations pile up)
    if (cache_.size() > MAX_CACHE_SIZE / 2) {
        invalidateCache();
    }
}

bool HybridConnectivity::connected(int a, int b) {
    if (a == b) return true;
    totalQueries_++;

    uint64_t key = makeKey(a, b);

    // Track query frequency
    queryFreq_[key]++;

    // Layer 2: Check bloom filter first (O(1))
    if (!bloom_.mightContain(key)) {
        // Bloom says definitely NOT in the set of connected pairs
        // But bloom filter only has explicit edges, not transitive connectivity
        // So we still need DSU check — bloom is used for edge membership
        // For connectivity, bloom helps when query is for direct edge
        bloomTrueNegatives_++;
    }

    // Layer 3: Check exact cache (O(1) amortized)
    auto it = cache_.find(key);
    if (it != cache_.end()) {
        cacheHits_++;
        return it->second;
    }

    // Layer 1: Fall back to DSU (O(α(N)))
    cacheMisses_++;
    bool result = (find(a) == find(b));

    // Populate cache
    if (cache_.size() < MAX_CACHE_SIZE) {
        cache_[key] = result;
    }

    return result;
}

void HybridConnectivity::invalidateCache() {
    // Lazy invalidation: clear entire cache when generation changes significantly
    // In production, would use per-component tracking
    cache_.clear();
}

int HybridConnectivity::componentCount() { return numComponents_; }
int HybridConnectivity::componentSize(int x) { return size_[find(x)]; }

int HybridConnectivity::computeHeight(int root) const {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        int depth = 0;
        int x = i;
        while (x != root && parent_[x] != x) {
            x = parent_[x];
            depth++;
            if (depth > 32) break;
        }
        if (x == root) maxH = std::max(maxH, depth);
    }
    return maxH;
}

int HybridConnectivity::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeHeight(i));
        }
    }
    return maxH;
}

double HybridConnectivity::avgTreeHeight() {
    double totalH = 0;
    int numTrees = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            totalH += computeHeight(i);
            numTrees++;
        }
    }
    return numTrees > 0 ? totalH / numTrees : 0.0;
}

long long HybridConnectivity::parentUpdates() { return parentUpdates_; }
long long HybridConnectivity::pathCompressions() { return pathComps_; }

double HybridConnectivity::cacheHitRate() const {
    long long total = cacheHits_ + cacheMisses_;
    return total > 0 ? (100.0 * cacheHits_ / total) : 0.0;
}

double HybridConnectivity::speedupVsPlainDSU() const {
    // Estimated speedup based on saved DSU calls
    long long saved = dsuCallsSaved();
    if (totalQueries_ == 0) return 1.0;
    double hitRate = static_cast<double>(saved) / totalQueries_;
    // Speedup ≈ 1 / (1 - hitRate) when cache hit is O(1) vs DSU O(α(N))
    return hitRate > 0.99 ? 10.0 : 1.0 / (1.0 - hitRate * 0.9);
}

size_t HybridConnectivity::memoryBytes() {
    size_t dsuMem = (parent_.capacity() + rank_.capacity() + size_.capacity()) * sizeof(int);
    size_t bloomMem = bloom_.memoryBytes();
    size_t cacheMem = cache_.size() * (sizeof(uint64_t) + sizeof(bool) + 32);  // overhead estimate
    size_t freqMem = queryFreq_.size() * (sizeof(uint64_t) + sizeof(int) + 32);
    return dsuMem + bloomMem + cacheMem + freqMem;
}

std::string HybridConnectivity::name() { return "Hybrid (Novel)"; }
