import { motion } from 'framer-motion';
import TopologyVisualizer from '../components/TopologyVisualizer';
import { networkStats } from '../data/mockResults';
import { Network as NetworkIcon, Users, Link2, Globe } from 'lucide-react';

export default function NetworkGraph() {
  const stats = [
    { icon: Users, label: 'Nodes', value: networkStats.totalUsers.toLocaleString(), color: 'text-blue-400' },
    { icon: Link2, label: 'Edges', value: networkStats.totalFriendships.toLocaleString(), color: 'text-green-400' },
    { icon: Globe, label: 'Components', value: networkStats.totalComponents.toLocaleString(), color: 'text-purple-400' },
    { icon: NetworkIcon, label: 'Density', value: networkStats.networkDensity.toString(), color: 'text-cyan-400' },
  ];

  return (
    <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8">
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
      >
        <h1 className="text-2xl font-bold text-white flex items-center gap-2 mb-2">
          <NetworkIcon className="w-6 h-6 text-accent-blue" />
          Network Graph Visualizer
        </h1>
        <p className="text-sm text-text-muted mb-6">
          Interactive force-directed graph with configurable topologies
        </p>
      </motion.div>

      {/* Stats row */}
      <div className="grid grid-cols-2 md:grid-cols-4 gap-4 mb-6">
        {stats.map((stat, i) => {
          const Icon = stat.icon;
          return (
            <motion.div
              key={stat.label}
              initial={{ opacity: 0, y: 20 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ delay: i * 0.1 }}
              className="glass-card p-4 flex items-center gap-3"
            >
              <Icon className={`w-5 h-5 ${stat.color}`} />
              <div>
                <div className="text-lg font-bold text-white">{stat.value}</div>
                <div className="text-xs text-text-muted">{stat.label}</div>
              </div>
            </motion.div>
          );
        })}
      </div>

      {/* Graph Visualizer */}
      <TopologyVisualizer />

      {/* Info cards */}
      <div className="grid md:grid-cols-3 gap-4 mt-6">
        <motion.div
          initial={{ opacity: 0, y: 20 }}
          animate={{ opacity: 1, y: 0 }}
          transition={{ delay: 0.3 }}
          className="glass-card p-4"
        >
          <h4 className="font-semibold text-white mb-2">🎲 Random Topology</h4>
          <p className="text-xs text-text-muted">Edges randomly distributed. Represents real social network friendship patterns with power-law degree distribution.</p>
        </motion.div>
        <motion.div
          initial={{ opacity: 0, y: 20 }}
          animate={{ opacity: 1, y: 0 }}
          transition={{ delay: 0.4 }}
          className="glass-card p-4"
        >
          <h4 className="font-semibold text-white mb-2">⛓️ Chain Topology</h4>
          <p className="text-xs text-text-muted">Worst case for Naive DSU: creates a linear chain where find() traverses all N nodes. Height = N-1.</p>
        </motion.div>
        <motion.div
          initial={{ opacity: 0, y: 20 }}
          animate={{ opacity: 1, y: 0 }}
          transition={{ delay: 0.5 }}
          className="glass-card p-4"
        >
          <h4 className="font-semibold text-white mb-2">⭐ Star Topology</h4>
          <p className="text-xs text-text-muted">Best case for Union by Rank: all nodes connect to center. Height = 1. Demonstrates rank optimization clearly.</p>
        </motion.div>
      </div>
    </div>
  );
}
