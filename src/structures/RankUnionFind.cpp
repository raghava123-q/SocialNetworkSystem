#include "RankUnionFind.h"
#include <algorithm>

void RankUnionFind::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    rank_.resize(n + 1, 0);
    size_.resize(n + 1, 1);
    rankHistogram_.assign(32, 0);
    numComponents_ = n;
    parentUpdates_ = 0;
    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        rank_[i] = 0;
        size_[i] = 1;
    }
}

// Walk to root — NO path compression
int RankUnionFind::find(int x) {
    while (parent_[x] != x) {
        x = parent_[x];
    }
    return x;
}

void RankUnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    // Union by rank: attach smaller-rank tree under larger-rank tree
    if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    if (rank_[ra] == rank_[rb]) rank_[ra]++;
    numComponents_--;
    parentUpdates_++;
}

bool RankUnionFind::connected(int a, int b) {
    return find(a) == find(b);
}

int RankUnionFind::componentCount() { return numComponents_; }

int RankUnionFind::componentSize(int x) { return size_[find(x)]; }

int RankUnionFind::computeHeight(int root) const {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        int depth = 0;
        int x = i;
        while (x != root && parent_[x] != x) {
            x = parent_[x];
            depth++;
            if (depth > 32) break;  // rank-bounded: max log2(N)
        }
        if (x == root) maxH = std::max(maxH, depth);
    }
    return maxH;
}

int RankUnionFind::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeHeight(i));
        }
    }
    return maxH;
}

double RankUnionFind::avgTreeHeight() {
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

void RankUnionFind::updateRankHistogram() {
    rankHistogram_.assign(32, 0);
    for (int i = 1; i <= n_; ++i) {
        if (rank_[i] < 32) rankHistogram_[rank_[i]]++;
    }
}

long long RankUnionFind::parentUpdates() { return parentUpdates_; }
long long RankUnionFind::pathCompressions() { return 0; }

size_t RankUnionFind::memoryBytes() {
    return (parent_.capacity() + rank_.capacity() + size_.capacity()) * sizeof(int);
}

std::string RankUnionFind::name() { return "Union by Rank"; }
