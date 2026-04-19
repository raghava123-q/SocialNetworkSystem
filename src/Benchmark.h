#pragma once
#include "structures/IUnionFind.h"
#include "DataLoader.h"
#include <vector>
#include <string>
#include <memory>

struct BenchmarkResult {
    std::string structureName;
    std::string datasetName;
    int numUsers = 0;
    int numOperations = 0;

    // Timing (milliseconds)
    double unionTimeMs = 0;
    double findTimeMs = 0;
    double componentCountTimeMs = 0;
    double totalTimeMs = 0;
    double throughputOpsPerSec = 0;

    // Structural metrics
    int maxTreeHeight = 0;
    double avgTreeHeight = 0;
    long long parentUpdateCount = 0;
    long long pathCompressionCount = 0;
    int numComponentsFinal = 0;
    int largestComponentSize = 0;
    int smallestComponentSize = 0;

    // Memory
    size_t peakMemoryBytes = 0;

    // Hybrid-specific
    double cacheHitRate = 0;
    long long bloomTrueNegatives = 0;
    long long bloomFalsePositives = 0;
    double speedupVsDSU = 0;

    // AVL-specific
    int avlHeight = 0;
    int avlRotations = 0;

    // Grade
    std::string grade;
};

class BenchmarkEngine {
public:
    void run(int numUsers);
    const std::vector<BenchmarkResult>& getResults() const { return results_; }
    void printResults() const;
    void saveResults(const std::string& path) const;
    void printComparisonTable() const;

private:
    BenchmarkResult benchmarkStructure(
        IUnionFind* structure,
        const std::string& datasetName,
        const std::vector<std::pair<int,int>>& edges,
        const std::vector<std::pair<int,int>>& queries,
        int numUsers
    );

    BenchmarkResult benchmarkMixed(
        IUnionFind* structure,
        const std::string& datasetName,
        const std::vector<DataLoader::Operation>& ops,
        int numUsers
    );

    std::string assignGrade(const BenchmarkResult& r) const;

    std::vector<BenchmarkResult> results_;
};
