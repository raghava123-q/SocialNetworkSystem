#pragma once
#include "IUnionFind.h"
#include "AdjacencyList.h"
#include <vector>
#include <string>

// BFS/DFS Graph baseline — traditional graph traversal for connectivity
// O(V+E) per query — used to prove DSU superiority empirically
class BFSGraph : public IUnionFind {
public:
    BFSGraph() : n_(0), edgeCount_(0) {}
    explicit BFSGraph(int n) { reset(n); }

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
    bool bfsConnected(int a, int b);
    int bfsComponentSize(int x);

    AdjacencyList graph_;
    int n_;
    int edgeCount_;
};
