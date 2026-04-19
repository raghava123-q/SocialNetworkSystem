#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>

// Union by Rank ONLY — no path compression
// Guarantees tree height ≤ log₂(N) via rank-based merging
class RankUnionFind : public IUnionFind {
public:
    RankUnionFind() : n_(0), numComponents_(0), parentUpdates_(0) {}
    explicit RankUnionFind(int n) { reset(n); }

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

    // Rank histogram access
    const std::vector<int>& getRankHistogram() const { return rankHistogram_; }

private:
    int computeHeight(int root) const;
    void updateRankHistogram();

    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
    std::vector<int> rankHistogram_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
};
