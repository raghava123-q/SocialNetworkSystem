import { structures, networkStats, hybridCacheStats } from '../data/mockResults';

const API_BASE = 'http://localhost:3001/api';

export const api = {
  getStructures: () => Promise.resolve(structures),
  getNetworkStats: () => Promise.resolve(networkStats),
  getHybridStats: () => Promise.resolve(hybridCacheStats),
  
  checkConnection: (userA, userB, structureName) => {
    const connected = Math.random() > 0.4;
    return Promise.resolve({
      connected,
      componentSizeA: Math.floor(Math.random() * 50000) + 1,
      componentSizeB: connected ? undefined : Math.floor(Math.random() * 50000) + 1,
      findTime: Math.random() * 0.5,
      pathLength: Math.floor(Math.random() * 5) + 1,
    });
  },

  analyzeCommunity: (userId) => {
    const size = Math.floor(Math.random() * 80000) + 100;
    return Promise.resolve({
      userId,
      componentSize: size,
      estimatedFriends: Math.floor(size * 0.06),
      networkRank: Math.floor(Math.random() * 1847) + 1,
      percentOfNetwork: ((size / 100000) * 100).toFixed(1),
    });
  },

  exportResults: () => {
    const data = {
      generated: new Date().toISOString(),
      dataset: "friendships_300000",
      system: { users: 100000, operations: 300000 },
      results: structures.map(s => ({
        name: s.name,
        grade: s.grade,
        complexity: s.complexity,
        datasets: s.datasets,
      })),
      recommendation: "Hybrid DSU",
      hybridStats: hybridCacheStats,
      networkStats,
    };
    return Promise.resolve(data);
  }
};
