#include "NaiveUnionFind.h"
#include <algorithm>

void NaiveUnionFind::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    size_.resize(n + 1, 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        size_[i] = 1;
    }
}

// Iterative walk to root — NO path compression
int NaiveUnionFind::find(int x) {
    while (parent_[x] != x) {
        x = parent_[x];
    }
    return x;
}

// Attach right root to left root — NO rank consideration
void NaiveUnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    // Always attach rb under ra (worst-case behavior on chain)
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    numComponents_--;
    parentUpdates_++;
}

bool NaiveUnionFind::connected(int a, int b) {
    return find(a) == find(b);
}

int NaiveUnionFind::componentCount() {
    return numComponents_;
}

int NaiveUnionFind::componentSize(int x) {
    return size_[find(x)];
}

int NaiveUnionFind::computeHeight(int root) const {
    // BFS/DFS to compute height of tree rooted at 'root'
    int maxH = 0;
    // Use iterative approach: for each node, trace path to root and count depth
    // This is O(N * H) but only called for metrics, not in hot path
    for (int i = 1; i <= n_; ++i) {
        if (i == root) continue;
        int depth = 0;
        int x = i;
        while (x != root && parent_[x] != x) {
            x = parent_[x];
            depth++;
            if (depth > n_) break;  // safety
        }
        if (x == root) {
            maxH = std::max(maxH, depth);
        }
    }
    return maxH;
}

int NaiveUnionFind::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeHeight(i));
        }
    }
    return maxH;
}

double NaiveUnionFind::avgTreeHeight() {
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

long long NaiveUnionFind::parentUpdates() { return parentUpdates_; }
long long NaiveUnionFind::pathCompressions() { return 0; }

size_t NaiveUnionFind::memoryBytes() {
    return (parent_.capacity() + size_.capacity()) * sizeof(int);
}

std::string NaiveUnionFind::name() { return "Naive Union-Find"; }
