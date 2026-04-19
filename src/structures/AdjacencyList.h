#pragma once
#include <vector>

// Simple adjacency list graph representation
class AdjacencyList {
public:
    AdjacencyList() : n_(0) {}
    explicit AdjacencyList(int n) : n_(n), adj_(n + 1) {}

    void resize(int n) {
        n_ = n;
        adj_.assign(n + 1, std::vector<int>());
    }

    void addEdge(int a, int b) {
        if (a < 0 || a > n_ || b < 0 || b > n_) return;
        adj_[a].push_back(b);
        adj_[b].push_back(a);
    }

    const std::vector<int>& neighbors(int x) const {
        return adj_[x];
    }

    int degree(int x) const {
        return static_cast<int>(adj_[x].size());
    }

    int numNodes() const { return n_; }

    size_t memoryBytes() const {
        size_t mem = adj_.capacity() * sizeof(std::vector<int>);
        for (const auto& v : adj_) {
            mem += v.capacity() * sizeof(int);
        }
        return mem;
    }

    void clear() {
        for (auto& v : adj_) v.clear();
    }

private:
    int n_;
    std::vector<std::vector<int>> adj_;
};
