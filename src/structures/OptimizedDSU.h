#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>

// Optimized DSU: Union by Rank + Path Compression (path halving)
// Achieves amortized O(α(N)) per operation — the PRODUCTION structure
class OptimizedDSU : public IUnionFind {
public:
    OptimizedDSU() : n_(0), numComponents_(0), parentUpdates_(0), pathComps_(0) {}
    explicit OptimizedDSU(int n) { reset(n); }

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

    int largestComponent() const;
    int smallestComponent() const;

private:
    int computeHeight(int root) const;

    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
    long long pathComps_;
};
