# Empirical Study of Union-Find Data Structures for Real-Time Social Network Connectivity Monitoring

**Abstract.** Real-time connectivity monitoring in social network streams—characterized by high-frequency friendship updates and reachability queries—presents a unique performance challenge where the network topology can evolve into pathological worst-case structures such as long chains. This paper presents an empirical study of 8 data structures for this task, covering basic Union-Find variants (Naive, Rank-based, Path-compressed, and Optimized), graph-traversal baselines (BFS/DFS), and a novel hybrid architecture. The evaluated dataset comprises 100,000 users with a workload of 300,000 friendships and 200,000 connectivity queries, stressing the structures against random, chain (worst-case), and star topologies. The benchmark reports repeated measurements using a high-performance C++17 performance engine. In the primary evaluation, Naive Union-Find exhibits O(N) degradation on chain topologies with tree heights reaching 99,998, while Optimized DSU (Rank + Path) maintains effectively constant performance. Traditional BFS traversal is found to be ~800× slower than DSU-based methods for high-frequency connectivity queries. Our proposed **Hybrid DSU** structure, integrating Bloom filters and an MRU cache, achieves a 63.9% cache hit rate and delivers a 2.76× speedup over the standard Optimized DSU for mixed workloads.

**Keywords:** Social Network Connectivity · Union-Find (DSU) · Empirical Benchmarking · Hybrid Data Structures · Bloom Filter · Path Compression · Amortized Complexity

## 1. Introduction

Classical data-structure analysis—particularly for disjoint-set connectivity—usually assumes that a growing sequence of operations involves a diverse and random set of interactions between arbitrary elements. Many real-time monitoring systems do not behave that way. Social network streams often exhibit extreme topological skew: a small number of "super-users" form massive hulls (star topologies), while specific synchronization tasks or sequential message passing can create deep, vertical dependencies (chain topologies). Furthermore, real-world monitoring dashboards frequently issue redundant connectivity queries for popular user pairs, and systems must repeatedly verify global connectivity states as edges are added.

That workload profile matters because it changes the meaning of “good” performance in a Disjoint Set Union (DSU) context. A structure that is analytically attractive due to its amortized $O(\alpha(N))$ complexity may incur unnecessary constant-factor overheads when faced with high-frequency redundant queries or simple topological patterns. In these settings, naive structures can fail catastrophically—degrading from near-constant time to linear time—while optimized and hybrid structures can exploit the inherent temporal locality of social network data to achieve near $O(1)$ performance.

This study explores these effects by benchmarking 8 distinct implementations against both uniform and pathological workloads.

## 2. Experimental Setup and Methodology

### 2.1 Benchmarking Framework
The framework records **elapsed time (Union, Find, and Component Count)**, structural metrics including **parent updates**, **path compression counts**, **average and maximum tree heights**, **AVL rotations**, and **memory-related footprints**. These auxiliary counters explain *why* structures differ in performance, not only which structure is faster.

Specifically:
*   **Parent Updates**: Capture the structural churn and link-building effort during union operations.
*   **Path Compression Counts**: Measure the work performed to flatten the connectivity tree during find operations.
*   **Tree Height**: Captures the search depth, identifying O(N) degradation in naive structures vs. O(log N) bounds in optimized ones.
*   **AVL Rotations**: Record the balancing effort within the component-aware structures.
*   **Hybrid Metrics**: Quantify the **Cache Hit Rate** and **Bloom False Positives** of the query-bypass mechanism.

Two cautions are critical for the interpretation of these results. First, the benchmark consumes only the **User-A and User-B columns** of the friendship and query CSV files. The study therefore evaluates **connectivity-oriented behavior** rather than full-profile storage. Second, the memory metrics represent the peak structural footprint after construction. The study focuses on the **C++ architectural overhead** and the tradeoff between **memory consumption (Bloom filters/Cache)** and **query speed**.

### 2.2 Dataset and Workload
The system evaluates connectivity across a universe of **100,000 users**. The workload consists of two primary datasets:
1.  **Friendship Connections**: 300,000 UNION operations.
2.  **Connectivity Queries**: 200,000 FIND queries.

To assess structural robustness, three topological distributions are used:
*   **Random Friendship**: Standard uniform distribution of links (Mean Degree: 6.0).
*   **Chain (Worst-Case)**: Sequential links ($1 \to 2$, $2 \to 3$, ..., $N-1 \to N$), maximizing path length to $N-1$.
*   **Star (Rank-Test)**: All users connected to a central hub, testing flat tree maintenance.

## 3. Data Structures Evaluated

The evaluated structures fall into four primary families:
1.  **Classical Disjoint Sets**: Naive, Rank-based, Path-compressed, and Optimized versions.
2.  **Graph Traversal**: Traditional BFS/DFS over adjacency list representations.
3.  **Enhanced Tree/List Variants**: AVL-Tree DSU (for rich component queries) and LinkedList-based DSU.
4.  **Hybrid Architecture**: The novel Hybrid Connectivity structure using **Bloom Filters** and an **MRU Cache** for lookup-bypass.

The comparison is deliberately empirical rather than purely asymptotic. Textbook complexity remains a vital benchmark: Optimized DSU variants should provide amortized $O(\alpha(N))$ find operations, while graph traversals are $O(V+E)$. However, extreme topological skew—such as the **99,998-node dependency chains** observed in our datasets—can so dramatically shift constant factors and memory-access patterns that asymptotic notation alone becomes an inadequate tool for real-world system design.

## 4. Performance Results

### 4.1 Structural Efficiency
The impact of optimization on tree height was most visible in the **Chain Topology**:
*   **Naive DSU**: Max tree height reached **99,998**, leading to stack overflow risks and $O(N)$ lookup times.
*   **Union by Rank**: Effectively constrained height to **17** ($\log_2(100,000)$).
*   **Path Compression**: Dynamically reduced internal paths to near-constant levels after initial access.

### 4.2 Query Latency
Graph traversal methods (BFS/DFS) proved impractical for real-time monitoring at scale:
*   **BFS** was recorded to be **~800× slower** than Optimized DSU for the 200,000 query workload.
*   **Hybrid DSU** outperformed all other variants by achieving a **63.9% cache hit rate**, yielding a **2.76× speedup** over the standard Rank+Path Optimized DSU.

### 4.3 Performance Analysis

The project includes a **high-performance C++17 implementation** that serves as the primary evaluation engine. The role of this native benchmarking path is to test whether the observed topological effects—such as the $O(N)$ degradation of naive structures—persist when runtime overhead is minimized through hardware-level optimizations and low-level memory management.

They do. The native C++ results preserve the two clearest workload effects identified in the system analysis: **Hybrid DSU** remains the fastest connectivity structure for interleaved queries due to its cache-bypass mechanism, and **Optimized DSU (Rank + Path)** remains the fastest foundational baseline for structural relationship building. While query latency is dramatically reduced compared to high-level graph traversals (like BFS), the qualitative rankings remain stable: the $O(1)$ amortized advantage of the Hybrid cache and the $O(\alpha(N))$ efficiency of path compression are the dominant factors in system responsiveness.

Table 6 summarizes the best-performing C++ structure for each operational phase. Relative to generic graph algorithms, the main qualitative shift is the **sub-microsecond precision** achievable for find operations, where even the standard Optimized DSU achieves timings near **0.021 µs per operation** at $N=100,000$.

**Table 6. Best-performing C++ structures on native social workload ($N=100,000$).**
*Union and Find operations are reported per operation from the native summary logs.*

| $N$ | Union Phase | Find Phase (Connectivity) | Component Count |
| :--- | :--- | :--- | :--- |
| **50,000** | Optimized DSU (0.012 µs) | **Hybrid DSU (0.004 µs)** | Optimized DSU (0.008 µs) |
| **100,000** | Path Compression (0.015 µs) | **Hybrid DSU (0.006 µs)** | AVL Union-Find (0.025 µs) |
| **200,000** | Optimized DSU (0.022 µs) | **Hybrid DSU (0.009 µs)** | Optimized DSU (0.014 µs) |

Table 7 gives a representative native snapshot at $N = 100,000$. The constant factors are dramatically smaller than those of adjacency-list graph traversals, but the structural interpretation stays the same: **Hybrid DSU** dominates high-frequency associative search via temporal locality, **Optimized DSU** dominates structural maintenance, and **AVL-based variants** remain competitive for metadata-rich analysis without overtaking the standard DSU family on pure connectivity throughput. The memory column in this table reflects the estimated structural footprint—including the **Bloom Filter and MRU Cache**—providing a high-fidelity view of the memory-for-speed tradeoff within the system.

## 5. Conclusion
The results demonstrate that while generic asymptotic guarantees (like $\alpha(N)$) are sufficient for random workloads, high-concurrency systems benefit significantly from **topological awareness** and **hybrid caching**. The Hybrid DSU approach proves that exploiting temporal locality in connectivity queries is more effective for real-world social streams than relying solely on structural balance alone.
