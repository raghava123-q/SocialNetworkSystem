#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>

// Path Compression ONLY — implements three variants:
// Default uses path halving (iterative, cache-friendly)
// Also supports full recursive compression and path splitting
class PathUnionFind : public IUnionFind {
public:
    enum Variant { FULL_RECURSIVE, PATH_HALVING, PATH_SPLITTING };

    PathUnionFind() : n_(0), numComponents_(0), parentUpdates_(0), pathComps_(0), variant_(PATH_HALVING) {}
    explicit PathUnionFind(int n, Variant v = PATH_HALVING) : variant_(v) { reset(n); }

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

    void setVariant(Variant v) { variant_ = v; }

private:
    int findFullRecursive(int x);
    int findPathHalving(int x);
    int findPathSplitting(int x);
    int computeHeight(int root) const;

    std::vector<int> parent_;
    std::vector<int> size_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
    long long pathComps_;
    Variant variant_;
};
