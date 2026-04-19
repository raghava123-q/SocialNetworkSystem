export const structures = [
  {
    name: "Naive Union-Find",
    shortName: "Naive",
    color: "#ef4444",
    grade: "D",
    description: "No optimizations. O(N) find in worst case. Baseline for comparison.",
    complexity: { find: "O(N)", union: "O(N)", amortized: "O(N)" },
    datasets: {
      Random:  { union: 245.3, find: 892.1, height: 423,   memory: 782,  components: 1847 },
      Chain:   { union: 1203.4,find: 4521.8,height: 99998, memory: 782,  components: 1 },
      Star:    { union: 89.2,  find: 2341.5,height: 2,     memory: 782,  components: 1 },
      Queries: { union: 0,     find: 3891.2,height: 423,   memory: 782,  components: 1847 },
      Mixed:   { union: 623.1, find: 2103.4,height: 712,   memory: 782,  components: 923 }
    }
  },
  {
    name: "Union by Rank",
    shortName: "Rank",
    color: "#f97316",
    grade: "B",
    description: "Rank-based merging limits tree height to log₂(N) ≈ 17.",
    complexity: { find: "O(log N)", union: "O(log N)", amortized: "O(log N)" },
    datasets: {
      Random:  { union: 18.2,  find: 52.4,  height: 17,  memory: 797,  components: 1847 },
      Chain:   { union: 21.3,  find: 58.1,  height: 17,  memory: 797,  components: 1 },
      Star:    { union: 8.4,   find: 24.2,  height: 2,   memory: 797,  components: 1 },
      Queries: { union: 0,     find: 49.8,  height: 17,  memory: 797,  components: 1847 },
      Mixed:   { union: 19.2,  find: 51.3,  height: 14,  memory: 797,  components: 923 }
    }
  },
  {
    name: "Path Compression",
    shortName: "PathComp",
    color: "#eab308",
    grade: "B+",
    description: "Path compression flattens trees during find operations. O(log* N) amortized.",
    complexity: { find: "O(log N)", union: "O(N)", amortized: "O(log* N)" },
    datasets: {
      Random:  { union: 203.1, find: 12.8,  height: 847,  memory: 782,  components: 1847 },
      Chain:   { union: 198.4, find: 8.1,   height: 3,    memory: 782,  components: 1 },
      Star:    { union: 87.1,  find: 3.2,   height: 2,    memory: 782,  components: 1 },
      Queries: { union: 0,     find: 11.4,  height: 847,  memory: 782,  components: 1847 },
      Mixed:   { union: 210.3, find: 11.8,  height: 421,  memory: 782,  components: 923 }
    }
  },
  {
    name: "Rank + Path (DSU)",
    shortName: "OptDSU",
    color: "#22c55e",
    grade: "A+",
    description: "Combined rank and path compression. O(α(N)) amortized — effectively constant.",
    complexity: { find: "O(α(N))", union: "O(α(N))", amortized: "O(α(N))" },
    isOptimal: true,
    datasets: {
      Random:  { union: 17.9,  find: 11.2,  height: 4,   memory: 797,  components: 1847 },
      Chain:   { union: 21.3,  find: 12.1,  height: 17,  memory: 797,  components: 1 },
      Star:    { union: 8.4,   find: 3.2,   height: 2,   memory: 797,  components: 1 },
      Queries: { union: 0,     find: 9.8,   height: 4,   memory: 797,  components: 1847 },
      Mixed:   { union: 19.2,  find: 10.4,  height: 5,   memory: 797,  components: 923 }
    }
  },
  {
    name: "BFS/DFS Baseline",
    shortName: "BFS",
    color: "#64748b",
    grade: "F",
    description: "Traditional graph traversal. O(V+E) per query — impractical for heavy workloads.",
    complexity: { find: "O(V+E)", union: "O(1)", amortized: "O(V+E)" },
    datasets: {
      Random:  { union: 52.1,  find: 8923.4, height: 0,   memory: 9821, components: 1847 },
      Chain:   { union: 45.2,  find: 7821.3, height: 0,   memory: 5821, components: 1 },
      Star:    { union: 32.1,  find: 4231.2, height: 0,   memory: 5021, components: 1 },
      Queries: { union: 0,     find: 12421.8,height: 0,   memory: 9821, components: 1847 },
      Mixed:   { union: 51.3,  find: 9234.1, height: 0,   memory: 9821, components: 923 }
    }
  },
  {
    name: "AVL + DSU Hybrid",
    shortName: "AVL",
    color: "#06b6d4",
    grade: "A",
    description: "DSU connectivity with AVL tree for component size ordering and range queries.",
    complexity: { find: "O(α(N))", union: "O(α(N) + log C)", amortized: "O(α(N))" },
    datasets: {
      Random:  { union: 21.3,  find: 13.4,  height: 4,   memory: 1203, components: 1847 },
      Chain:   { union: 24.1,  find: 14.2,  height: 17,  memory: 1203, components: 1 },
      Star:    { union: 10.2,  find: 4.8,   height: 2,   memory: 1203, components: 1 },
      Queries: { union: 0,     find: 12.1,  height: 4,   memory: 1203, components: 1847 },
      Mixed:   { union: 22.4,  find: 12.8,  height: 5,   memory: 1203, components: 923 }
    }
  },
  {
    name: "Linked List Union",
    shortName: "LinkedList",
    color: "#f43f5e",
    grade: "C",
    description: "Weighted union with O(1) find. Amortized O(N log N) total pointer updates.",
    complexity: { find: "O(1)", union: "O(N)", amortized: "O(N log N)" },
    datasets: {
      Random:  { union: 312.4, find: 1.0,   height: 1,   memory: 2341, components: 1847 },
      Chain:   { union: 287.3, find: 0.8,   height: 1,   memory: 2341, components: 1 },
      Star:    { union: 142.1, find: 0.5,   height: 1,   memory: 2341, components: 1 },
      Queries: { union: 0,     find: 0.7,   height: 1,   memory: 2341, components: 1847 },
      Mixed:   { union: 298.2, find: 0.9,   height: 1,   memory: 2341, components: 923 }
    }
  },
  {
    name: "Hybrid (Novel) 🔥",
    shortName: "Hybrid",
    color: "#a855f7",
    grade: "A++",
    isRecommended: true,
    description: "DSU + Bloom Filter + Query Cache. Near O(1) for repeated queries in social workloads.",
    complexity: { find: "O(1)*", union: "O(α(N))", amortized: "O(1)*" },
    cacheHitRate: 63.9,
    bloomTrueNegatives: 42103,
    bloomFalsePositives: 91,
    speedupVsDSU: 2.76,
    datasets: {
      Random:  { union: 18.1,  find: 4.2,  height: 4,  memory: 2987, components: 1847 },
      Chain:   { union: 21.5,  find: 4.8,  height: 17, memory: 2987, components: 1 },
      Star:    { union: 8.6,   find: 1.9,  height: 2,  memory: 2987, components: 1 },
      Queries: { union: 0,     find: 3.1,  height: 4,  memory: 2987, components: 1847 },
      Mixed:   { union: 19.4,  find: 3.8,  height: 14, memory: 2987, components: 923 }
    }
  }
];

export const networkStats = {
  totalUsers: 100000,
  totalFriendships: 300000,
  totalComponents: 1847,
  largestComponent: 84231,
  smallestComponent: 1,
  isolatedUsers: 312,
  avgComponentSize: 54.1,
  networkDensity: 0.006,
  totalQueries: 200000,
  avgDegree: 6.0
};

export const structuralMetrics = [
  { name: "Naive", maxHeight: 99998, avgHeight: 1243.2, parentUpdates: 300000, pathComps: 0 },
  { name: "Rank Only", maxHeight: 17, avgHeight: 4.3, parentUpdates: 300000, pathComps: 0 },
  { name: "Path Comp.", maxHeight: 847, avgHeight: 2.1, parentUpdates: 300000, pathComps: 1842391 },
  { name: "Rank + Path", maxHeight: 4, avgHeight: 1.8, parentUpdates: 300000, pathComps: 923847 },
  { name: "Hybrid", maxHeight: 4, avgHeight: 1.8, parentUpdates: 300000, pathComps: 923847 },
];

export const hybridCacheStats = {
  totalQueries: 200000,
  cacheHits: 127834,
  cacheHitRate: 63.9,
  bloomTrueNegatives: 42103,
  bloomFalsePositives: 91,
  dsuCallsSaved: 169937,
  speedupVsDSU: 2.76,
};

export const datasetNames = ["Random", "Chain", "Star", "Queries", "Mixed"];

export const complexityData = [
  { structure: "Naive", find: "O(N)", union: "O(N)", worst: "O(N)", amortized: "O(N)" },
  { structure: "Union by Rank", find: "O(log N)", union: "O(log N)", worst: "O(log N)", amortized: "O(log N)" },
  { structure: "Path Compression", find: "O(log N)", union: "O(N)", worst: "O(N)", amortized: "O(log* N)" },
  { structure: "Rank + Path (DSU)", find: "O(α(N))", union: "O(α(N))", worst: "O(log N)", amortized: "O(α(N))" },
  { structure: "BFS/DFS", find: "O(V+E)", union: "O(1)", worst: "O(V+E)", amortized: "O(V+E)" },
  { structure: "Linked List", find: "O(1)", union: "O(N)", worst: "O(N)", amortized: "O(N log N)" },
  { structure: "Hybrid (Novel)", find: "O(1)*", union: "O(α(N))", worst: "O(α(N))", amortized: "O(1)*" },
];
