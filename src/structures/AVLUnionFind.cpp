#include "AVLUnionFind.h"
#include <algorithm>

void AVLUnionFind::reset(int n) {
    n_ = n;
    parent_.resize(n + 1);
    rank_.resize(n + 1, 0);
    size_.resize(n + 1, 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    pathComps_ = 0;
    avlRotations_ = 0;
    destroyAVL(avlRoot_);
    avlRoot_ = nullptr;

    for (int i = 0; i <= n; ++i) {
        parent_[i] = i;
        rank_[i] = 0;
        size_[i] = 1;
    }
    // Insert all singleton components into AVL
    for (int i = 1; i <= n; ++i) {
        avlRoot_ = insert(avlRoot_, 1, i);
    }
}

// Path halving find (same as OptimizedDSU)
int AVLUnionFind::find(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        pathComps_++;
        x = parent_[x];
    }
    return x;
}

void AVLUnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return;

    // Remove old components from AVL
    avlRoot_ = removeNode(avlRoot_, size_[ra], ra);
    avlRoot_ = removeNode(avlRoot_, size_[rb], rb);

    // DSU merge
    if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    if (rank_[ra] == rank_[rb]) rank_[ra]++;
    numComponents_--;
    parentUpdates_++;

    // Insert merged component into AVL
    avlRoot_ = insert(avlRoot_, size_[ra], ra);
}

bool AVLUnionFind::connected(int a, int b) {
    return find(a) == find(b);
}

int AVLUnionFind::componentCount() { return numComponents_; }
int AVLUnionFind::componentSize(int x) { return size_[find(x)]; }

// AVL operations
int AVLUnionFind::height(AVLNode* node) const {
    return node ? node->height : 0;
}

int AVLUnionFind::balanceFactor(AVLNode* node) const {
    return node ? height(node->left) - height(node->right) : 0;
}

void AVLUnionFind::updateHeight(AVLNode* node) {
    if (node) {
        node->height = 1 + std::max(height(node->left), height(node->right));
    }
}

AVLUnionFind::AVLNode* AVLUnionFind::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    avlRotations_++;
    return x;
}

AVLUnionFind::AVLNode* AVLUnionFind::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    avlRotations_++;
    return y;
}

AVLUnionFind::AVLNode* AVLUnionFind::balance(AVLNode* node) {
    updateHeight(node);
    int bf = balanceFactor(node);

    // Left-Left
    if (bf > 1 && balanceFactor(node->left) >= 0)
        return rotateRight(node);
    // Left-Right
    if (bf > 1 && balanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right-Right
    if (bf < -1 && balanceFactor(node->right) <= 0)
        return rotateLeft(node);
    // Right-Left
    if (bf < -1 && balanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

AVLUnionFind::AVLNode* AVLUnionFind::insert(AVLNode* node, int size, int rootId) {
    if (!node) return new AVLNode(size, rootId);

    // Use (size, rootId) as composite key
    if (size < node->size || (size == node->size && rootId < node->rootId))
        node->left = insert(node->left, size, rootId);
    else
        node->right = insert(node->right, size, rootId);

    return balance(node);
}

AVLUnionFind::AVLNode* AVLUnionFind::findMin(AVLNode* node) {
    while (node->left) node = node->left;
    return node;
}

AVLUnionFind::AVLNode* AVLUnionFind::removeNode(AVLNode* node, int size, int rootId) {
    if (!node) return nullptr;

    if (size < node->size || (size == node->size && rootId < node->rootId)) {
        node->left = removeNode(node->left, size, rootId);
    } else if (size > node->size || (size == node->size && rootId > node->rootId)) {
        node->right = removeNode(node->right, size, rootId);
    } else {
        // Found the node
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        }
        AVLNode* successor = findMin(node->right);
        node->size = successor->size;
        node->rootId = successor->rootId;
        node->right = removeNode(node->right, successor->size, successor->rootId);
    }
    return balance(node);
}

void AVLUnionFind::destroyAVL(AVLNode* node) {
    if (!node) return;
    destroyAVL(node->left);
    destroyAVL(node->right);
    delete node;
}

void AVLUnionFind::inorderCollect(AVLNode* node, std::vector<std::pair<int,int>>& result) const {
    if (!node) return;
    inorderCollect(node->right, result);  // descending order (largest first)
    result.push_back({node->size, node->rootId});
    inorderCollect(node->left, result);
}

int AVLUnionFind::avlHeight() const {
    return height(avlRoot_);
}

std::vector<int> AVLUnionFind::kLargestComponents(int k) {
    std::vector<std::pair<int,int>> all;
    inorderCollect(avlRoot_, all);
    std::vector<int> result;
    for (int i = 0; i < std::min(k, (int)all.size()); ++i) {
        result.push_back(all[i].first);
    }
    return result;
}

std::vector<int> AVLUnionFind::componentsInSizeRange(int lo, int hi) {
    std::vector<std::pair<int,int>> all;
    inorderCollect(avlRoot_, all);
    std::vector<int> result;
    for (auto& [sz, id] : all) {
        if (sz >= lo && sz <= hi) result.push_back(sz);
    }
    return result;
}

int AVLUnionFind::computeDSUHeight(int root) const {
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

int AVLUnionFind::maxTreeHeight() {
    int maxH = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            maxH = std::max(maxH, computeDSUHeight(i));
        }
    }
    return maxH;
}

double AVLUnionFind::avgTreeHeight() {
    double totalH = 0;
    int numTrees = 0;
    for (int i = 1; i <= n_; ++i) {
        if (parent_[i] == i && size_[i] > 1) {
            totalH += computeDSUHeight(i);
            numTrees++;
        }
    }
    return numTrees > 0 ? totalH / numTrees : 0.0;
}

long long AVLUnionFind::parentUpdates() { return parentUpdates_; }
long long AVLUnionFind::pathCompressions() { return pathComps_; }

size_t AVLUnionFind::memoryBytes() {
    size_t dsuMem = (parent_.capacity() + rank_.capacity() + size_.capacity()) * sizeof(int);
    // AVL nodes
    size_t avlMem = numComponents_ * sizeof(AVLNode);
    return dsuMem + avlMem;
}

std::string AVLUnionFind::name() { return "AVL + DSU Hybrid"; }
