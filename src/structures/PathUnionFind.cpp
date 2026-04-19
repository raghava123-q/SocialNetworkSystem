#include "PathUnionFind.h"
#include <algorithm>

void PathUnionFind::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    size_.resize(n + 1, 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    pathComps_ = 0;
    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        size_[i] = 1;
    }
}

// Variant A: Full recursive path compression
int PathUnionFind::findFullRecursive(int x) {
    if (parent_[x] != x) {
        int root = findFullRecursive(parent_[x]);
        if (parent_[x] != root) {
            parent_[x] = root;
            pathComps_++;
        }
        return root;
    }
    return x;
}

// Variant B: Path halving (iterative, cache-friendly)
int PathUnionFind::findPathHalving(int x) {
    while (parent_[x] != x) {
        int grandparent = parent_[parent_[x]];
        if (parent_[x] != grandparent) {
            parent_[x] = grandparent;
            pathComps_++;
        }
        x = parent_[x];
    }
    return x;
}

// Variant C: Path splitting
int PathUnionFind::findPathSplitting(int x) {
    while (parent_[x] != x) {
        int next = parent_[x];
        int grandparent = parent_[next];
        if (next != x && grandparent != next) {
            parent_[x] = grandparent;
            pathComps_++;
        }
        x = next;
    }
    return x;
}

int PathUnionFind::find(int x) {
    switch (variant_) {
        case FULL_RECURSIVE:  return findFullRecursive(x);
        case PATH_HALVING:    return findPathHalving(x);
        case PATH_SPLITTING:  return findPathSplitting(x);
    }
    return findPathHalving(x);
}

// No rank — always attach rb under ra (same as Naive unite)
void PathUnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    parent_[rb] = ra;
    size_[ra] += size_[rb];
    numComponents_--;
    parentUpdates_++;
}

bool PathUnionFind::connected(int a, int b) {
    return find(a) == find(b);
}

int PathUnionFind::componentCount() { return numComponents_; }
int PathUnionFind::componentSize(int x) { return size_[find(x)]; }

int PathUnionFind::computeHeight(int root) const {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        int depth = 0;
        int x = i;
        while (x != root && parent_[x] != x) {
            x = parent_[x];
            depth++;
            if (depth > n_) break;
        }
        if (x == root) maxH = std::max(maxH, depth);
    }
    return maxH;
}

int PathUnionFind::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeHeight(i));
        }
    }
    return maxH;
}

double PathUnionFind::avgTreeHeight() {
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

long long PathUnionFind::parentUpdates() { return parentUpdates_; }
long long PathUnionFind::pathCompressions() { return pathComps_; }

size_t PathUnionFind::memoryBytes() {
    return (parent_.capacity() + size_.capacity()) * sizeof(int);
}

std::string PathUnionFind::name() {
    switch (variant_) {
        case FULL_RECURSIVE: return "Path Compression (Recursive)";
        case PATH_HALVING:   return "Path Compression (Halving)";
        case PATH_SPLITTING: return "Path Compression (Splitting)";
    }
    return "Path Compression";
}
