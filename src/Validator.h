#pragma once
#include "structures/IUnionFind.h"
#include <vector>
#include <string>
#include <utility>

// Correctness validation engine for all Union-Find structures
class Validator {
public:
    struct ValidationResult {
        bool passed;
        std::string testName;
        std::string details;
    };

    void runAll(int numUsers);
    void printResults() const;
    void saveResults(const std::string& path) const;
    bool allPassed() const;

private:
    void validateCrossStructureAgreement(int numUsers);
    void validateComponentCount(int numUsers);
    void validateUnionOperation(int numUsers);
    void validatePerformanceSanity(int numUsers);

    std::vector<ValidationResult> results_;
};
