#include "LinkedListUnionFind.h"
#include <algorithm>

void LinkedListUnionFind::reset(int n) {
    n_ = n;
    nodes_.resize(n + 1);
    numComponents_ = n;
    parentUpdates_ = 0;
    totalPointerUpdates_ = 0;

    for (int i = 0; i <= n; ++i) {
        nodes_[i].representative = i;
        nodes_[i].next = -1;
        nodes_[i].head = i;
        nodes_[i].tail = i;
        nodes_[i].setSize = 1;
    }
}

// O(1) find — just return the representative pointer
int LinkedListUnionFind::find(int x) {
    return nodes_[x].representative;
}

void LinkedListUnionFind::unite(int a, int b) {
    int repA = find(a);
    int repB = find(b);
    if (repA == repB) return;

    // Weighted union: append shorter list to longer
    int headA = nodes_[repA].head;
    int headB = nodes_[repB].head;

    // Ensure A is the larger set
    if (nodes_[headA].setSize < nodes_[headB].setSize) {
        std::swap(headA, headB);
    }

    // Append list B to list A
    int tailA = nodes_[headA].tail;
    nodes_[tailA].next = headB;

    // Update all representatives in list B → point to headA's representative
    int current = headB;
    while (current != -1) {
        nodes_[current].representative = nodes_[headA].representative;
        nodes_[current].head = headA;
        totalPointerUpdates_++;
        current = nodes_[current].next;
    }

    // Update tail and size of merged list
    nodes_[headA].tail = nodes_[headB].tail;
    nodes_[headA].setSize += nodes_[headB].setSize;

    numComponents_--;
    parentUpdates_++;
}

bool LinkedListUnionFind::connected(int a, int b) {
    return find(a) == find(b);
}

int LinkedListUnionFind::componentCount() { return numComponents_; }

int LinkedListUnionFind::componentSize(int x) {
    int head = nodes_[x].head;
    return nodes_[head].setSize;
}

// Linked list doesn't have tree height
int LinkedListUnionFind::maxTreeHeight() { return 1; }
double LinkedListUnionFind::avgTreeHeight() { return 1.0; }

long long LinkedListUnionFind::parentUpdates() { return parentUpdates_; }
long long LinkedListUnionFind::pathCompressions() { return totalPointerUpdates_; }

size_t LinkedListUnionFind::memoryBytes() {
    return nodes_.capacity() * sizeof(Node);
}

std::string LinkedListUnionFind::name() { return "Linked List Union"; }
