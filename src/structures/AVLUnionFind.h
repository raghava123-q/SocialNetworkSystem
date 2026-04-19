#pragma once
#include "IUnionFind.h"
#include <vector>
#include <string>
#include <map>
#include <set>

// AVL-tree backed Union-Find with component size ordering
// Uses OptimizedDSU for connectivity + AVL tree for component size queries
class AVLUnionFind : public IUnionFind {
public:
    AVLUnionFind() : n_(0), numComponents_(0), parentUpdates_(0), pathComps_(0), 
                     avlRoot_(nullptr), avlRotations_(0) {}
    explicit AVLUnionFind(int n) { reset(n); }
    ~AVLUnionFind() { destroyAVL(avlRoot_); }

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

    // AVL-specific queries
    int avlHeight() const;
    int avlRotationCount() const { return avlRotations_; }
    std::vector<int> kLargestComponents(int k);
    std::vector<int> componentsInSizeRange(int lo, int hi);

private:
    // AVL Node
    struct AVLNode {
        int size;       // component size (key)
        int rootId;     // DSU root ID
        AVLNode* left;
        AVLNode* right;
        int height;
        AVLNode(int s, int r) : size(s), rootId(r), left(nullptr), right(nullptr), height(1) {}
    };

    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    void updateHeight(AVLNode* node);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* balance(AVLNode* node);
    AVLNode* insert(AVLNode* node, int size, int rootId);
    AVLNode* removeNode(AVLNode* node, int size, int rootId);
    AVLNode* findMin(AVLNode* node);
    void destroyAVL(AVLNode* node);
    void inorderCollect(AVLNode* node, std::vector<std::pair<int,int>>& result) const;
    int computeDSUHeight(int root) const;

    // DSU arrays
    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<int> size_;
    int n_;
    int numComponents_;
    long long parentUpdates_;
    long long pathComps_;

    // AVL tree
    AVLNode* avlRoot_;
    int avlRotations_;
};
