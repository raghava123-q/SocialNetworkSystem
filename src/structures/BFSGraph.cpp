#include "BFSGraph.h"
#include <queue>
#include <vector>

void BFSGraph::reset(int n) {
    n_ = n;
    edgeCount_ = 0;
    graph_.resize(n);
}

void BFSGraph::unite(int a, int b) {
    graph_.addEdge(a, b);
    edgeCount_++;
}

// find() returns the node itself (no parent structure in BFS)
int BFSGraph::find(int x) {
    return x;
}

// BFS from a, check if b is reachable — O(V+E) per query
bool BFSGraph::bfsConnected(int a, int b) {
    if (a == b) return true;
    std::vector<bool> visited(n_ + 1, false);
    std::queue<int> q;
    q.push(a);
    visited[a] = true;
    while (!q.empty()) {
        int curr = q.front(); q.pop();
        if (curr == b) return true;
        for (int neighbor : graph_.neighbors(curr)) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return false;
}

bool BFSGraph::connected(int a, int b) {
    return bfsConnected(a, b);
}

// Count connected components via BFS — O(V+E)
int BFSGraph::componentCount() {
    std::vector<bool> visited(n_ + 1, false);
    int count = 0;
    for (int i = 1; i <= n_; ++i) {
        if (!visited[i]) {
            count++;
            std::queue<int> q;
            q.push(i);
            visited[i] = true;
            while (!q.empty()) {
                int curr = q.front(); q.pop();
                for (int neighbor : graph_.neighbors(curr)) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }
        }
    }
    return count;
}

int BFSGraph::bfsComponentSize(int x) {
    std::vector<bool> visited(n_ + 1, false);
    std::queue<int> q;
    q.push(x);
    visited[x] = true;
    int count = 0;
    while (!q.empty()) {
        int curr = q.front(); q.pop();
        count++;
        for (int neighbor : graph_.neighbors(curr)) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return count;
}

int BFSGraph::componentSize(int x) {
    return bfsComponentSize(x);
}

int BFSGraph::maxTreeHeight() {
    // BFS doesn't have tree height — return 0
    return 0;
}

double BFSGraph::avgTreeHeight() {
    return 0.0;
}

long long BFSGraph::parentUpdates() { return edgeCount_; }
long long BFSGraph::pathCompressions() { return 0; }

size_t BFSGraph::memoryBytes() {
    return graph_.memoryBytes();
}

std::string BFSGraph::name() { return "BFS/DFS Baseline"; }
