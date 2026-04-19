#!/bin/bash
# ═══════════════════════════════════════════════════════════════
# Social Network Connectivity Monitoring System - Build & Run
# ═══════════════════════════════════════════════════════════════

set -e

echo "╔═══════════════════════════════════════════════════════╗"
echo "║  Social Network Connectivity Monitoring System        ║"
echo "║  Build & Run Script                                   ║"
echo "╚═══════════════════════════════════════════════════════╝"
echo ""

# Step 1: Copy data files
echo "=== [1/4] Preparing Data Files ==="
mkdir -p data
for f in ../friendships_300000.csv ../users_100000.csv ../test_chain_unions_100000.csv \
         ../test_star_unions_100000.csv ../test_connectivity_queries_200000.csv \
         ../test_mixed_workload_300000.csv; do
    if [ -f "$f" ]; then
        cp "$f" data/
        echo "  ✓ Copied $(basename $f)"
    fi
done
echo ""

# Step 2: Build C++ Backend
echo "=== [2/4] Building C++ Backend ==="
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc 2>/dev/null || echo 4)
cd ..
echo "  ✓ Build complete"
echo ""

# Step 3: Run Benchmarks
echo "=== [3/4] Running Benchmarks ==="
mkdir -p results
./build/social_network
echo "  ✓ Benchmarks complete"
echo ""

# Step 4: Start React Frontend
echo "=== [4/4] Starting React Frontend ==="
cd frontend
if [ ! -d "node_modules" ]; then
    npm install
fi
npm run dev &
FRONTEND_PID=$!
cd ..

echo ""
echo "╔═══════════════════════════════════════════════════════╗"
echo "║  All systems running!                                 ║"
echo "║  Frontend: http://localhost:5173                      ║"
echo "║  Results:  ./results/                                 ║"
echo "║  Press Ctrl+C to stop frontend                        ║"
echo "╚═══════════════════════════════════════════════════════╝"

wait $FRONTEND_PID
