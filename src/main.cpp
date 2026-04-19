#include <iostream>
#include <string>
#include <filesystem>
#include "Benchmark.h"
#include "Validator.h"
#include "DataLoader.h"
#include "utils/ColorConsole.h"
#include "utils/Timer.h"
#include "utils/MemoryTracker.h"

static const int NUM_USERS = 100000;

int main() {
    // Fast I/O
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Print banner
    std::cout << Color::BOLD_MAGENTA;
    std::cout << R"(
╔══════════════════════════════════════════════════════════════════════╗
║                                                                      ║
║   ███████╗ ██████╗  ██████╗██╗ █████╗ ██╗                           ║
║   ██╔════╝██╔═══██╗██╔════╝██║██╔══██╗██║                           ║
║   ███████╗██║   ██║██║     ██║███████║██║                            ║
║   ╚════██║██║   ██║██║     ██║██╔══██║██║                            ║
║   ███████║╚██████╔╝╚██████╗██║██║  ██║███████╗                       ║
║   ╚══════╝ ╚═════╝  ╚═════╝╚═╝╚═╝  ╚═╝╚══════╝                    ║
║                                                                      ║
║   NETWORK CONNECTIVITY MONITORING SYSTEM                             ║
║   Real-Time Social Network Analysis Engine                           ║
║                                                                      ║
║   100,000 Users | 300,000 Friendships | 8 Data Structures            ║
║                                                                      ║
╚══════════════════════════════════════════════════════════════════════╝
)" << Color::RESET;

    // Create results directory
    std::filesystem::create_directories("results");

    Timer totalTimer;
    totalTimer.start();

    // Phase 1: Run Benchmarks
    std::cout << Color::BOLD_CYAN << "\n[PHASE 1] Running Performance Benchmarks..." << Color::RESET << std::endl;
    BenchmarkEngine benchmark;
    benchmark.run(NUM_USERS);
    benchmark.printResults();
    benchmark.saveResults("results/performance_log.txt");

    // Phase 2: Run Validation
    std::cout << Color::BOLD_CYAN << "\n[PHASE 2] Running Correctness Validation..." << Color::RESET << std::endl;
    Validator validator;
    validator.runAll(NUM_USERS);
    validator.printResults();
    validator.saveResults("results/validation_output.txt");

    // Phase 3: Memory Report
    std::cout << Color::BOLD_CYAN << "\n[PHASE 3] Memory Analysis..." << Color::RESET << std::endl;
    std::cout << "  Current Process Memory: " << MemoryTracker::formatBytes(MemoryTracker::getCurrentMemoryBytes()) << std::endl;
    std::cout << "  Peak Process Memory:    " << MemoryTracker::formatBytes(MemoryTracker::getPeakMemoryBytes()) << std::endl;

    std::cout << "\n  Theoretical Memory per Structure (" << NUM_USERS << " users):" << std::endl;
    std::cout << "    Naive:     " << MemoryTracker::formatBytes(MemoryTracker::theoreticalDSUMemory(NUM_USERS, false, true)) << std::endl;
    std::cout << "    Rank:      " << MemoryTracker::formatBytes(MemoryTracker::theoreticalDSUMemory(NUM_USERS, true, true)) << std::endl;
    std::cout << "    OptDSU:    " << MemoryTracker::formatBytes(MemoryTracker::theoreticalDSUMemory(NUM_USERS, true, true)) << std::endl;
    std::cout << "    Hybrid:    " << MemoryTracker::formatBytes(MemoryTracker::theoreticalDSUMemory(NUM_USERS, true, true))
              << " + 2 MB (Bloom) + cache" << std::endl;

    totalTimer.stop();

    // Final Summary
    std::cout << Color::BOLD_GREEN << "\n╔══════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║                    EXECUTION COMPLETE                        ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "╠══════════════════════════════════════════════════════════════╣" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║  Total Execution Time: " << std::fixed << std::setprecision(2)
              << totalTimer.elapsedSec() << " seconds" << std::setw(30) << "" << "║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║  Validation: " << (validator.allPassed() ? "ALL PASSED ✅" : "SOME FAILED ❌")
              << std::setw(40) << "" << "║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║  Results: results/performance_log.txt" << std::setw(25) << "" << "║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "║  Validation: results/validation_output.txt" << std::setw(19) << "" << "║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_GREEN << "╚══════════════════════════════════════════════════════════════╝" << Color::RESET << std::endl;

    // Complexity Reference Table
    std::cout << Color::BOLD_WHITE << "\n╔══════════════════════════════════════════════════════════════════════════════╗" << Color::RESET << std::endl;
    std::cout << Color::BOLD_WHITE << "║                    TABLE 5: COMPLEXITY REFERENCE                            ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_WHITE << "╠══════════════════════╦══════════╦══════════╦══════════╦══════════════════════╣" << Color::RESET << std::endl;
    std::cout << Color::BOLD_WHITE << "║ Structure            ║ Find     ║ Union    ║ Worst    ║ Amortized            ║" << Color::RESET << std::endl;
    std::cout << Color::BOLD_WHITE << "╠══════════════════════╬══════════╬══════════╬══════════╬══════════════════════╣" << Color::RESET << std::endl;
    std::cout << "║ Naive                ║  O(N)    ║  O(N)    ║  O(N)    ║    O(N)              ║" << std::endl;
    std::cout << "║ Union by Rank        ║ O(logN)  ║ O(logN)  ║ O(logN)  ║  O(logN)             ║" << std::endl;
    std::cout << "║ Path Compression     ║ O(logN)  ║  O(N)    ║  O(N)    ║ O(log*N)             ║" << std::endl;
    std::cout << "║ Rank + Path (DSU)    ║ O(a(N))  ║ O(a(N))  ║ O(logN)  ║  O(a(N))             ║" << std::endl;
    std::cout << "║ BFS/DFS              ║ O(V+E)   ║  O(1)    ║ O(V+E)   ║  O(V+E)              ║" << std::endl;
    std::cout << "║ Linked List          ║  O(1)    ║  O(N)    ║  O(N)    ║ O(NlogN)             ║" << std::endl;
    std::cout << "║ Hybrid (Novel)       ║  O(1)*   ║ O(a(N))  ║ O(a(N))  ║  O(1)*               ║" << std::endl;
    std::cout << Color::BOLD_WHITE << "╚══════════════════════╩══════════╩══════════╩══════════╩══════════════════════╝" << Color::RESET << std::endl;
    std::cout << Color::DIM << "  * amortized with cache hit rate >= 60%. a(N) = inverse Ackermann." << Color::RESET << std::endl;

    return 0;
}
