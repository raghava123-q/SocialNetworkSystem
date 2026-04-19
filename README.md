# Social Network Connectivity Monitoring System

## 📋 Overview
A research-grade, production-quality system for evaluating and comparing 8 different data structures for real-time social network connectivity monitoring. Built with high-performance C++17 backend and React.js visualization dashboard.

**Scale**: 100,000 users · 300,000 friendships · 200,000 queries · 8 data structures

## 🏗️ Architecture

```
SocialNetworkSystem/
├── src/                    # C++ Backend
│   ├── structures/         # 8 Union-Find implementations
│   ├── utils/              # Timer, Memory, Bloom Filter, Logger
│   ├── main.cpp            # Master orchestrator
│   ├── Benchmark.cpp/h     # Performance benchmarking engine
│   ├── Validator.cpp/h     # Correctness validation engine
│   └── DataLoader.cpp/h    # Fast CSV parser
├── frontend/               # React.js Dashboard
│   ├── src/components/     # Reusable UI components
│   └── src/pages/          # Application pages
├── report/                 # Research paper (Springer format)
├── data/                   # CSV datasets
└── results/                # Benchmark output files
```

## 📊 Data Structures Compared

| # | Structure | Find | Union | Amortized | Key Feature |
|---|-----------|------|-------|-----------|-------------|
| 1 | Naive Union-Find | O(N) | O(N) | O(N) | Baseline, no optimizations |
| 2 | Union by Rank | O(log N) | O(log N) | O(log N) | Height limited to log₂(N) |
| 3 | Path Compression | O(log N) | O(N) | O(log* N) | Flattens paths on find |
| 4 | Optimized DSU | O(α(N)) | O(α(N)) | O(α(N)) | Rank + Path combined |
| 5 | BFS/DFS Graph | O(V+E) | O(1) | O(V+E) | Traditional traversal |
| 6 | AVL + DSU | O(α(N)) | O(α(N)) | O(α(N)) | Rich component queries |
| 7 | Linked List | O(1) | O(N) | O(N log N) | Weighted union heuristic |
| 8 | **Hybrid DSU** 🔥 | **O(1)*** | **O(α(N))** | **O(1)*** | Bloom filter + cache |

*\* amortized with ≥60% cache hit rate*

## 🚀 Prerequisites

### C++ Backend
- **Compiler**: g++ 12+ or MSVC 2019+ (C++17 support required)
- **Build**: CMake 3.16+
- **OS**: Windows 10/11 or Linux

### React Frontend
- **Node.js**: 18+
- **npm**: 9+

## ⚡ Quick Start

### Windows
```batch
cd SocialNetworkSystem
run_all.bat
```

### Linux/macOS
```bash
cd SocialNetworkSystem
chmod +x run_all.sh
./run_all.sh
```

### Manual Build

#### C++ Backend
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
# Copy CSV files to data/ directory first
./build/social_network    # Linux
build\Release\social_network.exe  # Windows
```

#### React Frontend
```bash
cd frontend
npm install
npm run dev
# Open http://localhost:5173
```

## 📁 Dataset Files

Place these CSV files in the `data/` directory (or parent directory):

| File | Format | Purpose |
|------|--------|---------|
| `friendships_300000.csv` | UserA,UserB | 300K random friendships |
| `users_100000.csv` | UserID | 100K user IDs |
| `test_chain_unions_100000.csv` | UserA,UserB | Chain topology (worst-case) |
| `test_star_unions_100000.csv` | UserA,UserB | Star topology (rank test) |
| `test_connectivity_queries_200000.csv` | UserA,UserB | 200K FIND operations |
| `test_mixed_workload_300000.csv` | Operation,UserA,UserB | Mixed UNION+FIND |

## 📈 Output

Results are written to `results/`:
- `performance_log.txt` — Full benchmark results with tables
- `validation_output.txt` — Correctness verification results
- `structural_metrics.txt` — Tree heights, rank distributions
- `worst_case_analysis.txt` — Chain/Star topology analysis

## 🎨 Frontend Dashboard

Navigate to `http://localhost:5173` after starting the frontend:

- **Home** — Overview cards with animated statistics
- **Analytics** — Interactive charts comparing all structures
- **Network Graph** — Force-directed graph visualization
- **Research Summary** — Paper findings and recommendations

## 📄 Research Paper

Full Springer LNCS format paper available at `report/research_paper.md`.

## 🏆 Key Findings

1. **Naive DSU** degrades to O(N) on chain topology — height reaches 99,998
2. **Union by Rank** provably limits height to log₂(N) = 17
3. **Optimized DSU** achieves O(α(N)) ≈ O(4) — effectively constant
4. **BFS** is ~800x slower than DSU for 200K queries
5. **Hybrid DSU** achieves 63.9% cache hit rate, 2.76x speedup over plain DSU

## 📜 License

Academic research project. MIT License.
