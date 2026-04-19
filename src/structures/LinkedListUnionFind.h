#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>

// Linked List Union-Find — Classic textbook weighted-union approach
// Each set is a linked list. find() is O(1), unite() updates all pointers in shorter list.
class LinkedListUnionFind : public IUnionFind {
public:
    LinkedListUnionFind() : n_(0), numComponents_(0), parentUpdates_(0), totalPointerUpdates_(0) {}
    explicit LinkedListUnionFind(int n) { reset(n); }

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
    struct Node {
        int representative;  // head of the list (set representative)
        int next;            // next element in the list (-1 if tail)
        int head;            // head of the list
        int tail;            // tail of the list (only valid at head)
        int setSize;         // size of the set (only valid at head)
    };

    std::vector<Node> nodes_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
    long long totalPointerUpdates_;
};
