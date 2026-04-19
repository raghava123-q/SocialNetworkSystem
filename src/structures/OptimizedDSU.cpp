#include "OptimizedDSU.h"
#include <algorithm>

void OptimizedDSU::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    rank_.resize(n + 1, 0);
    size_.resize(n + 1, 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    pathComps_ = 0;
    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        rank_[i] = 0;
        size_[i] = 1;
    }
}

// Path halving: iterative, cache-friendly compression
int OptimizedDSU::find(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];  // path halving
        pathComps_++;
        x = parent_[x];
    }
    return x;
}

// Union by rank with path halving
void OptimizedDSU::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    if (rank_[ra] == rank_[rb]) rank_[ra]++;
    numComponents_--;
    parentUpdates_++;
}

bool OptimizedDSU::connected(int a, int b) {
    return find(a) == find(b);
}

int OptimizedDSU::componentCount() { return numComponents_; }
int OptimizedDSU::componentSize(int x) { return size_[find(x)]; }

int OptimizedDSU::largestComponent() const {
    int maxSz = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i) maxSz = std::max(maxSz, size_[i]);
    }
    return maxSz;
}

int OptimizedDSU::smallestComponent() const {
    int minSz = n_ + 1;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i) minSz = std::min(minSz, size_[i]);
    }
    return minSz > n_ ? 0 : minSz;
}

int OptimizedDSU::computeHeight(int root) const {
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

int OptimizedDSU::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeHeight(i));
        }
    }
    return maxH;
}

double OptimizedDSU::avgTreeHeight() {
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

long long OptimizedDSU::parentUpdates() { return parentUpdates_; }
long long OptimizedDSU::pathCompressions() { return pathComps_; }

size_t OptimizedDSU::memoryBytes() {
    return (parent_.capacity() + rank_.capacity() + size_.capacity()) * sizeof(int);
}

std::string OptimizedDSU::name() { return "Rank + Path (DSU)"; }
