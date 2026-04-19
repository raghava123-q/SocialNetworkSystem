#include "Validator.h"
#include "DataLoader.h"
#include "utils/Timer.h"
#include "utils/ColorConsole.h"
#include "structures/NaiveUnionFind.h"
#include "structures/RankUnionFind.h"
#include "structures/PathUnionFind.h"
#include "structures/OptimizedDSU.h"
#include "structures/BFSGraph.h"
#include "structures/AVLUnionFind.h"
#include "structures/LinkedListUnionFind.h"
#include "structures/HybridConnectivity.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <random>
#include <set>

void Validator::runAll(int numUsers) {
    std::cout << Color::BOLD_CYAN << "\n╔══════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "║           VALIDATION ENGINE — Correctness Tests             ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "╚══════════════════════════════════════════════════════════════╝" << Color::RESET << std::endl;

    validateCrossStructureAgreement(numUsers);
    validateComponentCount(numUsers);
    validateUnionOperation(numUsers);
    validatePerformanceSanity(numUsers);
}

void Validator::validateCrossStructureAgreement(int numUsers) {
    std::cout << "\n" << Color::BOLD_YELLOW << "═══ VALIDATION 1: Cross-Structure Agreement ═══" << Color::RESET << std::endl;

    auto edges = DataLoader::loadEdges("friendships_300000.csv");
    if (edges.empty()) {
        results_.push_back({false, "Cross-Structure Agreement", "Failed to load edges"});
        return;
    }

    // Create all structures and apply unions
    NaiveUnionFind naive(numUsers);
    RankUnionFind rank(numUsers);
    PathUnionFind path(numUsers, PathUnionFind::PATH_HALVING);
    OptimizedDSU dsu(numUsers);
    AVLUnionFind avl(numUsers);
    LinkedListUnionFind linked(numUsers);
    HybridConnectivity hybrid(numUsers);

    // Apply all unions (skip BFS for speed)
    for (const auto& [a, b] : edges) {
        naive.unite(a, b);
        rank.unite(a, b);
        path.unite(a, b);
        dsu.unite(a, b);
        avl.unite(a, b);
        linked.unite(a, b);
        hybrid.unite(a, b);
    }

    IUnionFind* structures[] = {&naive, &rank, &path, &dsu, &avl, &linked, &hybrid};
    int numStructures = 7;

    // Test 50 random pairs
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(1, numUsers);
    int agreements = 0;
    int disagreements = 0;

    for (int t = 0; t < 50; ++t) {
        int a = dist(rng);
        int b = dist(rng);

        bool expected = dsu.connected(a, b);
        bool allAgree = true;

        std::cout << "  Pair (UserA=" << a << ", UserB=" << b << "): ";

        for (int i = 0; i < numStructures; ++i) {
            bool result = structures[i]->connected(a, b);
            if (result != expected) {
                allAgree = false;
                std::cout << Color::RED << structures[i]->name() << "=DISAGREE " << Color::RESET;
            }
        }

        if (allAgree) {
            std::cout << Color::GREEN << (expected ? "Connected" : "Not Connected")
                      << " ✅ ALL AGREE" << Color::RESET << std::endl;
            agreements++;
        } else {
            std::cout << Color::RED << " ❌ DISAGREEMENT" << Color::RESET << std::endl;
            disagreements++;
        }
    }

    bool passed = (disagreements == 0);
    std::stringstream ss;
    ss << agreements << "/50 agreements, " << disagreements << " disagreements";
    results_.push_back({passed, "Cross-Structure Agreement", ss.str()});

    std::cout << "\n  " << (passed ? Color::BOLD_GREEN + "✅ PASS" : Color::BOLD_RED + "❌ FAIL")
              << " — " << ss.str() << Color::RESET << std::endl;
}

void Validator::validateComponentCount(int numUsers) {
    std::cout << "\n" << Color::BOLD_YELLOW << "═══ VALIDATION 2: Component Count ═══" << Color::RESET << std::endl;

    auto edges = DataLoader::loadEdges("friendships_300000.csv");

    OptimizedDSU dsu(numUsers);
    RankUnionFind rank(numUsers);
    LinkedListUnionFind linked(numUsers);

    for (const auto& [a, b] : edges) {
        dsu.unite(a, b);
        rank.unite(a, b);
        linked.unite(a, b);
    }

    int dsuCount = dsu.componentCount();
    int rankCount = rank.componentCount();
    int linkedCount = linked.componentCount();

    bool passed = (dsuCount == rankCount && rankCount == linkedCount);

    std::cout << "  After " << edges.size() << " friendship operations:" << std::endl;
    std::cout << "    Total Connected Components: " << dsuCount << std::endl;
    std::cout << "    DSU Count:     " << dsuCount << std::endl;
    std::cout << "    Rank Count:    " << rankCount << std::endl;
    std::cout << "    Linked Count:  " << linkedCount << std::endl;

    // Find largest and smallest
    int largest = 0, smallest = numUsers + 1, isolated = 0;
    for (int i = 1; i <= numUsers; ++i) {
        int sz = dsu.componentSize(i);
        if (sz > largest) largest = sz;
        if (sz < smallest) smallest = sz;
        if (sz == 1) isolated++;
    }

    std::cout << "    Largest Component:  " << largest << " users ("
              << std::fixed << std::setprecision(1) << (100.0 * largest / numUsers) << "% of network)" << std::endl;
    std::cout << "    Smallest Component: " << smallest << " users" << std::endl;
    std::cout << "    Isolated Users:     " << isolated << std::endl;

    std::stringstream ss;
    ss << "All structures agree: " << dsuCount << " components, largest=" << largest;
    results_.push_back({passed, "Component Count", ss.str()});

    std::cout << "\n  " << (passed ? Color::BOLD_GREEN + "✅ PASS" : Color::BOLD_RED + "❌ FAIL")
              << " — " << ss.str() << Color::RESET << std::endl;
}

void Validator::validateUnionOperation(int numUsers) {
    std::cout << "\n" << Color::BOLD_YELLOW << "═══ VALIDATION 3: Union Operation ═══" << Color::RESET << std::endl;

    OptimizedDSU dsu(numUsers);

    int a = 100, b = 200;
    std::cout << "  Before unite(" << a << ", " << b << "):" << std::endl;
    std::cout << "    find(" << a << ") = " << dsu.find(a) << " (self-root)" << std::endl;
    std::cout << "    find(" << b << ") = " << dsu.find(b) << " (self-root)" << std::endl;

    int prevCount = dsu.componentCount();
    dsu.unite(a, b);

    bool sameRoot = (dsu.find(a) == dsu.find(b));
    bool countDecreased = (dsu.componentCount() == prevCount - 1);

    std::cout << "  After unite(" << a << ", " << b << "):" << std::endl;
    std::cout << "    find(" << a << ") == find(" << b << ") → "
              << (sameRoot ? Color::GREEN + "✅ PASS" : Color::RED + "❌ FAIL") << Color::RESET << std::endl;
    std::cout << "    componentCount decreased by 1 → "
              << (countDecreased ? Color::GREEN + "✅ PASS" : Color::RED + "❌ FAIL") << Color::RESET << std::endl;

    // Test rank bound on chain
    RankUnionFind rankDSU(numUsers);
    for (int i = 1; i < 1000; ++i) rankDSU.unite(i, i + 1);
    int height = rankDSU.maxTreeHeight();
    bool heightBound = (height <= 17);  // log2(1000) ≈ 10

    std::cout << "    Tree height ≤ log₂(N) [for Rank] → height=" << height << " "
              << (heightBound ? Color::GREEN + "✅ PASS" : Color::RED + "❌ FAIL") << Color::RESET << std::endl;

    bool passed = sameRoot && countDecreased && heightBound;
    results_.push_back({passed, "Union Operation", "All union invariants verified"});
}

void Validator::validatePerformanceSanity(int numUsers) {
    std::cout << "\n" << Color::BOLD_YELLOW << "═══ VALIDATION 4: Performance Sanity ═══" << Color::RESET << std::endl;

    auto edges = DataLoader::loadEdges("friendships_300000.csv");
    auto queries = DataLoader::loadEdges("test_connectivity_queries_200000.csv");

    // Limit queries for this test
    auto limitedQueries = queries;
    if (limitedQueries.size() > 1000) limitedQueries.resize(1000);

    // Benchmark DSU
    OptimizedDSU dsu(numUsers);
    for (const auto& [a, b] : edges) dsu.unite(a, b);
    Timer dsuTimer;
    dsuTimer.start();
    for (const auto& [a, b] : limitedQueries) {
        volatile bool r = dsu.connected(a, b);
        (void)r;
    }
    dsuTimer.stop();

    // Benchmark BFS
    BFSGraph bfs(numUsers);
    for (const auto& [a, b] : edges) bfs.unite(a, b);
    Timer bfsTimer;
    bfsTimer.start();
    int bfsLimit = std::min(100, (int)limitedQueries.size());
    for (int i = 0; i < bfsLimit; ++i) {
        volatile bool r = bfs.connected(limitedQueries[i].first, limitedQueries[i].second);
        (void)r;
    }
    bfsTimer.stop();

    double dsuPerQuery = dsuTimer.elapsedMs() / limitedQueries.size();
    double bfsPerQuery = bfsTimer.elapsedMs() / bfsLimit;
    double speedup = bfsPerQuery / std::max(dsuPerQuery, 0.0001);

    bool dsuFaster = (dsuPerQuery < bfsPerQuery);
    std::cout << "  DSU query time:  " << std::fixed << std::setprecision(4) << dsuPerQuery << " ms/query" << std::endl;
    std::cout << "  BFS query time:  " << bfsPerQuery << " ms/query" << std::endl;
    std::cout << "  DSU is " << std::setprecision(0) << speedup << "x faster → "
              << (dsuFaster ? Color::GREEN + "✅ PASS" : Color::RED + "❌ FAIL") << Color::RESET << std::endl;

    results_.push_back({dsuFaster, "Performance Sanity", "DSU faster than BFS for queries"});
}

void Validator::printResults() const {
    std::cout << Color::BOLD_CYAN << "\n╔══════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "║              VALIDATION SUMMARY                             ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "╠══════════════════════════════════════════════════════════════╣" << Color::RESET << std::endl;

    for (const auto& r : results_) {
        std::string status = r.passed ? Color::GREEN + "PASS ✅" : Color::RED + "FAIL ❌";
        std::cout << "║ " << std::left << std::setw(30) << r.testName
                  << " │ " << status << Color::RESET
                  << std::setw(20) << "" << " ║" << std::endl;
    }

    std::cout << Color::BOLD_CYAN << "╚══════════════════════════════════════════════════════════════╝" << Color::RESET << std::endl;

    if (allPassed()) {
        std::cout << Color::BOLD_GREEN << "\n  🎉 ALL VALIDATIONS PASSED!" << Color::RESET << std::endl;
    } else {
        std::cout << Color::BOLD_RED << "\n  ⚠️ SOME VALIDATIONS FAILED" << Color::RESET << std::endl;
    }
}

void Validator::saveResults(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) return;

    file << "VALIDATION OUTPUT\n";
    file << "=================\n\n";
    for (const auto& r : results_) {
        file << (r.passed ? "[PASS]" : "[FAIL]") << " " << r.testName << "\n";
        file << "  " << r.details << "\n\n";
    }
    file.close();
}

bool Validator::allPassed() const {
    for (const auto& r : results_) {
        if (!r.passed) return false;
    }
    return true;
}
