#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>

// Naive Union-Find: Zero optimizations (baseline)
// find() walks to root iteratively with NO path compression
// unite() attaches right root to left root with NO rank consideration
class NaiveUnionFind : public IUnionFind {
public:
    NaiveUnionFind() : n_(0), numComponents_(0), parentUpdates_(0) {}
    explicit NaiveUnionFind(int n) { reset(n); }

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

private:
    int computeHeight(int root) const;

    std::vector<int> parent_;
    std::vector<int> size_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
};
