@echo off
REM ═══════════════════════════════════════════════════════════════
REM Social Network Connectivity Monitoring System - Build & Run (Windows)
REM ═══════════════════════════════════════════════════════════════

echo ══════════════════════════════════════════════════════════
echo   Social Network Connectivity Monitoring System
echo   Windows Build and Run Script
echo ══════════════════════════════════════════════════════════
echo.

REM Step 1: Copy data files
echo === [1/4] Preparing Data Files ===
if not exist data mkdir data
if exist ..\friendships_300000.csv copy /Y ..\friendships_300000.csv data\ >nul
if exist ..\users_100000.csv copy /Y ..\users_100000.csv data\ >nul
if exist ..\test_chain_unions_100000.csv copy /Y ..\test_chain_unions_100000.csv data\ >nul
if exist ..\test_star_unions_100000.csv copy /Y ..\test_star_unions_100000.csv data\ >nul
if exist ..\test_connectivity_queries_200000.csv copy /Y ..\test_connectivity_queries_200000.csv data\ >nul
if exist ..\test_mixed_workload_300000.csv copy /Y ..\test_mixed_workload_300000.csv data\ >nul
echo   Data files prepared.
echo.

REM Step 2: Build C++ Backend
echo === [2/4] Building C++ Backend ===
if not exist build mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
echo   Build complete.
echo.

REM Step 3: Run Benchmarks
echo === [3/4] Running Benchmarks ===
if not exist results mkdir results
build\Release\social_network.exe
echo   Benchmarks complete.
echo.

REM Step 4: Start React Frontend
echo === [4/4] Starting React Frontend ===
cd frontend
if not exist node_modules call npm install
start cmd /c "npm run dev"
cd ..

echo.
echo ══════════════════════════════════════════════════════════
echo   All systems running!
echo   Frontend: http://localhost:5173
echo   Results:  .\results\
echo ══════════════════════════════════════════════════════════
pause
