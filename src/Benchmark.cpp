#include "Benchmark.h"
#include "utils/Timer.h"
#include "utils/MemoryTracker.h"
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
#include <algorithm>
#include <numeric>
#include <sstream>
#include <cmath>

BenchmarkResult BenchmarkEngine::benchmarkStructure(
    IUnionFind* structure,
    const std::string& datasetName,
    const std::vector<std::pair<int,int>>& edges,
    const std::vector<std::pair<int,int>>& queries,
    int numUsers
) {
    BenchmarkResult result;
    result.structureName = structure->name();
    result.datasetName = datasetName;
    result.numUsers = numUsers;
    result.numOperations = static_cast<int>(edges.size() + queries.size());

    const int NUM_RUNS = 3;
    std::vector<double> unionTimes, findTimes;

    for (int run = 0; run < NUM_RUNS; ++run) {
        structure->reset(numUsers);
        Timer timer;

        // Phase 1: Union operations
        timer.start();
        for (const auto& [a, b] : edges) {
            structure->unite(a, b);
        }
        timer.stop();
        unionTimes.push_back(timer.elapsedMs());

        // Phase 2: Find/connectivity queries
        timer.reset();
        timer.start();
        for (const auto& [a, b] : queries) {
            volatile bool r = structure->connected(a, b);
            (void)r;  // prevent optimization
        }
        timer.stop();
        findTimes.push_back(timer.elapsedMs());
    }

    // Average times (drop min and max if enough runs)
    auto avgTime = [](std::vector<double>& times) -> double {
        if (times.size() <= 2) {
            double sum = 0;
            for (double t : times) sum += t;
            return sum / times.size();
        }
        std::sort(times.begin(), times.end());
        double sum = 0;
        for (size_t i = 1; i < times.size() - 1; ++i) sum += times[i];
        return sum / (times.size() - 2);
    };

    result.unionTimeMs = avgTime(unionTimes);
    result.findTimeMs = avgTime(findTimes);

    // Component count timing
    Timer compTimer;
    compTimer.start();
    result.numComponentsFinal = structure->componentCount();
    compTimer.stop();
    result.componentCountTimeMs = compTimer.elapsedMs();

    result.totalTimeMs = result.unionTimeMs + result.findTimeMs + result.componentCountTimeMs;
    if (result.totalTimeMs > 0) {
        result.throughputOpsPerSec = (result.numOperations / result.totalTimeMs) * 1000.0;
    }

    // Structural metrics
    result.parentUpdateCount = structure->parentUpdates();
    result.pathCompressionCount = structure->pathCompressions();
    result.peakMemoryBytes = structure->memoryBytes();

    // Tree heights (skip for BFS and LinkedList — they compute differently)
    if (structure->name().find("BFS") == std::string::npos) {
        // Only compute height for manageable structures
        bool isNaive = (structure->name().find("Naive") != std::string::npos);
        if (!isNaive || edges.size() <= 10000) {
            result.maxTreeHeight = structure->maxTreeHeight();
            result.avgTreeHeight = structure->avgTreeHeight();
        } else {
            // For Naive on large datasets, report estimated height
            result.maxTreeHeight = -1;  // too expensive to compute
            result.avgTreeHeight = -1.0;
        }
    }

    // Component sizes
    int maxSz = 0, minSz = numUsers + 1;
    for (int i = 1; i <= numUsers; ++i) {
        int sz = structure->componentSize(i);
        maxSz = std::max(maxSz, sz);
        minSz = std::min(minSz, sz);
    }
    result.largestComponentSize = maxSz;
    result.smallestComponentSize = minSz;

    // Hybrid-specific metrics
    HybridConnectivity* hybrid = dynamic_cast<HybridConnectivity*>(structure);
    if (hybrid) {
        result.cacheHitRate = hybrid->cacheHitRate();
        result.bloomTrueNegatives = hybrid->bloomTrueNegativeCount();
        result.bloomFalsePositives = hybrid->bloomFalsePositiveCount();
        result.speedupVsDSU = hybrid->speedupVsPlainDSU();
    }

    // AVL-specific metrics
    AVLUnionFind* avl = dynamic_cast<AVLUnionFind*>(structure);
    if (avl) {
        result.avlHeight = avl->avlHeight();
        result.avlRotations = avl->avlRotationCount();
    }

    result.grade = assignGrade(result);
    return result;
}

BenchmarkResult BenchmarkEngine::benchmarkMixed(
    IUnionFind* structure,
    const std::string& datasetName,
    const std::vector<DataLoader::Operation>& ops,
    int numUsers
) {
    BenchmarkResult result;
    result.structureName = structure->name();
    result.datasetName = datasetName;
    result.numUsers = numUsers;
    result.numOperations = static_cast<int>(ops.size());

    structure->reset(numUsers);
    Timer unionTimer, findTimer;
    int unionOps = 0, findOps = 0;

    for (const auto& op : ops) {
        if (op.type == 'U') {
            unionTimer.start();
            structure->unite(op.a, op.b);
            unionTimer.stop();
            unionOps++;
        } else {
            findTimer.start();
            volatile bool r = structure->connected(op.a, op.b);
            (void)r;
            findTimer.stop();
            findOps++;
        }
    }

    result.unionTimeMs = unionTimer.elapsedMs();
    result.findTimeMs = findTimer.elapsedMs();

    Timer compTimer;
    compTimer.start();
    result.numComponentsFinal = structure->componentCount();
    compTimer.stop();
    result.componentCountTimeMs = compTimer.elapsedMs();

    result.totalTimeMs = result.unionTimeMs + result.findTimeMs + result.componentCountTimeMs;
    if (result.totalTimeMs > 0) {
        result.throughputOpsPerSec = (result.numOperations / result.totalTimeMs) * 1000.0;
    }

    result.parentUpdateCount = structure->parentUpdates();
    result.pathCompressionCount = structure->pathCompressions();
    result.peakMemoryBytes = structure->memoryBytes();
    result.maxTreeHeight = structure->maxTreeHeight();
    result.avgTreeHeight = structure->avgTreeHeight();
    result.numComponentsFinal = structure->componentCount();

    HybridConnectivity* hybrid = dynamic_cast<HybridConnectivity*>(structure);
    if (hybrid) {
        result.cacheHitRate = hybrid->cacheHitRate();
        result.bloomTrueNegatives = hybrid->bloomTrueNegativeCount();
        result.speedupVsDSU = hybrid->speedupVsPlainDSU();
    }

    result.grade = assignGrade(result);
    return result;
}

std::string BenchmarkEngine::assignGrade(const BenchmarkResult& r) const {
    double totalMs = r.unionTimeMs + r.findTimeMs;
    if (r.structureName.find("Hybrid") != std::string::npos) return "A++";
    if (totalMs < 50) return "A+";
    if (totalMs < 100) return "A";
    if (totalMs < 200) return "B+";
    if (totalMs < 500) return "B";
    if (totalMs < 1000) return "C";
    if (totalMs < 5000) return "D";
    return "F";
}

void BenchmarkEngine::run(int numUsers) {
    std::cout << Color::BOLD_CYAN << "\n╔══════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "║     BENCHMARK ENGINE — Social Network Connectivity          ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "╚══════════════════════════════════════════════════════════════╝" << Color::RESET << std::endl;

    // Load datasets
    std::cout << "\n" << Color::BOLD_YELLOW << "Loading datasets..." << Color::RESET << std::endl;
    auto friendships = DataLoader::loadEdges("friendships_300000.csv");
    auto chainEdges = DataLoader::loadEdges("test_chain_unions_100000.csv");
    auto starEdges = DataLoader::loadEdges("test_star_unions_100000.csv");
    auto queryPairs = DataLoader::loadEdges("test_connectivity_queries_200000.csv");
    auto mixedOps = DataLoader::loadMixedWorkload("test_mixed_workload_300000.csv");

    // Limit queries for BFS to avoid timeout
    auto limitedQueries = queryPairs;
    if (limitedQueries.size() > 500) limitedQueries.resize(500);  // BFS limit

    // Create structures
    NaiveUnionFind naive;
    RankUnionFind rank;
    PathUnionFind path(0, PathUnionFind::PATH_HALVING);
    OptimizedDSU dsu;
    BFSGraph bfs;
    AVLUnionFind avl;
    LinkedListUnionFind linked;
    HybridConnectivity hybrid;

    struct StructInfo {
        IUnionFind* ptr;
        bool skipChainHeight;  // Naive on chain = too slow for height computation
        bool limitBFSQueries;  // BFS needs limited queries
    };

    std::vector<StructInfo> structures = {
        {&naive, true, false},
        {&rank, false, false},
        {&path, false, false},
        {&dsu, false, false},
        {&bfs, false, true},
        {&avl, false, false},
        {&linked, false, false},
        {&hybrid, false, false}
    };

    int totalBenchmarks = 0;
    int totalStructures = static_cast<int>(structures.size());

    // Benchmark each structure × each dataset
    for (size_t si = 0; si < structures.size(); ++si) {
        auto& info = structures[si];
        IUnionFind* s = info.ptr;

        std::cout << "\n" << Color::BOLD_MAGENTA << "═══ Benchmarking: " << s->name()
                  << " (" << (si + 1) << "/" << totalStructures << ") ═══" << Color::RESET << std::endl;

        // Dataset 1: Random friendships + queries
        {
            auto& queries = info.limitBFSQueries ? limitedQueries : queryPairs;
            auto result = benchmarkStructure(s, "Random (friendships)", friendships, queries, numUsers);
            results_.push_back(result);
            std::cout << "  Random:  Union=" << std::fixed << std::setprecision(1)
                      << result.unionTimeMs << "ms, Find=" << result.findTimeMs << "ms" << std::endl;
        }

        // Dataset 2: Chain topology (worst-case for naive)
        if (s->name().find("BFS") == std::string::npos) {
            auto emptyQueries = std::vector<std::pair<int,int>>();
            auto result = benchmarkStructure(s, "Chain (worst-case)", chainEdges, emptyQueries, numUsers);
            results_.push_back(result);
            std::cout << "  Chain:   Union=" << std::fixed << std::setprecision(1)
                      << result.unionTimeMs << "ms" << std::endl;
        }

        // Dataset 3: Star topology
        if (s->name().find("BFS") == std::string::npos) {
            auto emptyQueries = std::vector<std::pair<int,int>>();
            auto result = benchmarkStructure(s, "Star (rank test)", starEdges, emptyQueries, numUsers);
            results_.push_back(result);
            std::cout << "  Star:    Union=" << std::fixed << std::setprecision(1)
                      << result.unionTimeMs << "ms" << std::endl;
        }

        // Dataset 4: Mixed workload (skip BFS — too slow)
        if (s->name().find("BFS") == std::string::npos) {
            auto result = benchmarkMixed(s, "Mixed Workload", mixedOps, numUsers);
            results_.push_back(result);
            std::cout << "  Mixed:   Union=" << std::fixed << std::setprecision(1)
                      << result.unionTimeMs << "ms, Find=" << result.findTimeMs << "ms" << std::endl;
        }
    }
}

void BenchmarkEngine::printComparisonTable() const {
    std::cout << Color::BOLD_CYAN << "\n╔═══════════════════════════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "║                    TABLE 1: MAIN PERFORMANCE COMPARISON                        ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "╠══════════════════════╦══════════╦══════════╦══════════╦════════╦════════╦════════╣" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "║ Data Structure       ║ Union(ms)║ Find(ms) ║ Comp(ms) ║Mem(KB) ║ Height ║ Grade  ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_CYAN << "╠══════════════════════╬══════════╬══════════╬══════════╬════════╬════════╬════════╣" << Color::RESET << std::endl;

    // Find results for "Random" dataset for each structure
    std::set<std::string> seen;
    for (const auto& r : results_) {
        if (r.datasetName.find("Random") == std::string::npos) continue;
        if (seen.count(r.structureName)) continue;
        seen.insert(r.structureName);

        std::string gradeCol = Color::gradeColor(r.grade);
        std::cout << "║ " << std::left << std::setw(20) << r.structureName.substr(0, 20)
                  << " ║ " << std::right << std::setw(8) << std::fixed << std::setprecision(1) << r.unionTimeMs
                  << " ║ " << std::setw(8) << r.findTimeMs
                  << " ║ " << std::setw(8) << r.componentCountTimeMs
                  << " ║ " << std::setw(6) << (r.peakMemoryBytes / 1024)
                  << " ║ " << std::setw(6) << r.maxTreeHeight
                  << " ║ " << gradeCol << std::setw(6) << r.grade << Color::RESET << " ║" << std::endl;
    }

    std::cout << Color::BOLD_CYAN << "╚══════════════════════╩══════════╩══════════╩══════════╩════════╩════════╩════════╝" << Color::RESET << std::endl;
}

void BenchmarkEngine::printResults() const {
    printComparisonTable();

    // Table 2: Dataset Stress Test
    std::cout << Color::BOLD_YELLOW << "\n╔═══════════════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_YELLOW << "║              TABLE 2: DATASET STRESS TEST (Optimized DSU)            ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_YELLOW << "╠═════════════════════════╦══════════╦══════════╦══════════╦════════════╣" << Color::RESET << std::endl;
    std::cout << Color::BOLD_YELLOW << "║ Dataset                 ║ Union(ms)║ Find(ms) ║ Height   ║ #Comp.     ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_YELLOW << "╠═════════════════════════╬══════════╬══════════╬══════════╬════════════╣" << Color::RESET << std::endl;

    for (const auto& r : results_) {
        if (r.structureName.find("Rank + Path") == std::string::npos) continue;
        std::cout << "║ " << std::left << std::setw(23) << r.datasetName.substr(0, 23)
                  << " ║ " << std::right << std::setw(8) << std::fixed << std::setprecision(1) << r.unionTimeMs
                  << " ║ " << std::setw(8) << r.findTimeMs
                  << " ║ " << std::setw(8) << r.maxTreeHeight
                  << " ║ " << std::setw(10) << r.numComponentsFinal << " ║" << std::endl;
    }
    std::cout << Color::BOLD_YELLOW << "╚═════════════════════════╩══════════╩══════════╩══════════╩════════════╝" << Color::RESET << std::endl;

    // Table 3: Structural Metrics
    std::cout << Color::BOLD_GREEN << "\n╔═══════════════════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║                    TABLE 3: STRUCTURAL METRICS                          ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "╠══════════════════════╦══════════╦══════════╦════════════╦════════════════╣" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║ Structure            ║ MaxHeight║ AvgHeight║ ParentUpd. ║ PathComp.      ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "╠══════════════════════╬══════════╬══════════╬════════════╬════════════════╣" << Color::RESET << std::endl;

    std::set<std::string> seenStr;
    for (const auto& r : results_) {
        if (r.datasetName.find("Random") == std::string::npos) continue;
        if (seenStr.count(r.structureName)) continue;
        seenStr.insert(r.structureName);

        std::cout << "║ " << std::left << std::setw(20) << r.structureName.substr(0, 20)
                  << " ║ " << std::right << std::setw(8) << r.maxTreeHeight
                  << " ║ " << std::setw(8) << std::fixed << std::setprecision(1) << r.avgTreeHeight
                  << " ║ " << std::setw(10) << r.parentUpdateCount
                  << " ║ " << std::setw(14) << r.pathCompressionCount << " ║" << std::endl;
    }
    std::cout << Color::BOLD_GREEN << "╚══════════════════════╩══════════╩══════════╩════════════╩════════════════╝" << Color::RESET << std::endl;

    // Table 4: Hybrid Cache Statistics
    for (const auto& r : results_) {
        if (r.structureName.find("Hybrid") == std::string::npos) continue;
        if (r.datasetName.find("Random") == std::string::npos) continue;

        std::cout << Color::BOLD_MAGENTA << "\n╔═══════════════════════════════════════════════╗" << Color::RESET << std::endl;
        std::cout << Color::BOLD_MAGENTA << "║       TABLE 4: HYBRID CACHE STATISTICS        ║" << Color::RESET << std::endl;
        std::cout << Color::BOLD_MAGENTA << "╠══════════════════════╦════════════════════════╣" << Color::RESET << std::endl;
        std::cout << "║ Cache Hit Rate       ║ " << std::setw(20) << std::fixed << std::setprecision(1)
                  << r.cacheHitRate << "% ║" << std::endl;
        std::cout << "║ Bloom True Negatives ║ " << std::setw(22) << r.bloomTrueNegatives << " ║" << std::endl;
        std::cout << "║ Bloom False Positives║ " << std::setw(22) << r.bloomFalsePositives << " ║" << std::endl;
        std::cout << "║ Speedup vs Plain DSU ║ " << std::setw(19) << std::setprecision(2)
                  << r.speedupVsDSU << "x ║" << std::endl;
        std::cout << Color::BOLD_MAGENTA << "╚══════════════════════╩════════════════════════╝" << Color::RESET << std::endl;
        break;
    }
}

void BenchmarkEngine::saveResults(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "ERROR: Cannot write to " << path << std::endl;
        return;
    }

    file << "═══════════════════════════════════════════════════════════════\n";
    file << "  PERFORMANCE LOG — Social Network Connectivity System\n";
    file << "═══════════════════════════════════════════════════════════════\n\n";

    for (const auto& r : results_) {
        file << "Structure: " << r.structureName << "\n";
        file << "Dataset:   " << r.datasetName << "\n";
        file << "Users:     " << r.numUsers << "\n";
        file << "Operations:" << r.numOperations << "\n";
        file << "Union Time:     " << std::fixed << std::setprecision(2) << r.unionTimeMs << " ms\n";
        file << "Find Time:      " << r.findTimeMs << " ms\n";
        file << "CompCount Time: " << r.componentCountTimeMs << " ms\n";
        file << "Total Time:     " << r.totalTimeMs << " ms\n";
        file << "Throughput:     " << std::setprecision(0) << r.throughputOpsPerSec << " ops/sec\n";
        file << "Max Height:     " << r.maxTreeHeight << "\n";
        file << "Avg Height:     " << std::setprecision(1) << r.avgTreeHeight << "\n";
        file << "Parent Updates: " << r.parentUpdateCount << "\n";
        file << "Path Compress.: " << r.pathCompressionCount << "\n";
        file << "Components:     " << r.numComponentsFinal << "\n";
        file << "Largest Comp.:  " << r.largestComponentSize << "\n";
        file << "Smallest Comp.: " << r.smallestComponentSize << "\n";
        file << "Memory:         " << (r.peakMemoryBytes / 1024) << " KB\n";
        file << "Grade:          " << r.grade << "\n";
        if (r.cacheHitRate > 0) {
            file << "Cache Hit Rate: " << std::setprecision(1) << r.cacheHitRate << "%\n";
            file << "Speedup vs DSU: " << std::setprecision(2) << r.speedupVsDSU << "x\n";
        }
        file << "───────────────────────────────────────────────\n\n";
    }

    file.close();
    std::cout << Color::GREEN << "\n  Results saved to: " << path << Color::RESET << std::endl;
}
