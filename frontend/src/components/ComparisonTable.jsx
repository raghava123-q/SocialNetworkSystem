import { motion } from 'framer-motion';
import { complexityData } from '../data/mockResults';

const getComplexityColor = (complexity) => {
  if (complexity.includes('α') || complexity === 'O(1)' || complexity === 'O(1)*') return 'text-green-400';
  if (complexity.includes('log N') || complexity.includes('log*')) return 'text-yellow-400';
  if (complexity.includes('log C')) return 'text-cyan-400';
  if (complexity.includes('V+E')) return 'text-red-400';
  if (complexity === 'O(N)' || complexity.includes('N log N')) return 'text-orange-400';
  return 'text-gray-400';
};

export default function ComparisonTable() {
  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-6 overflow-x-auto"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Complexity Reference Table</h3>
      <table className="w-full text-sm">
        <thead>
          <tr className="border-b border-white/10">
            <th className="text-left py-3 px-4 text-text-muted font-medium">Structure</th>
            <th className="text-center py-3 px-4 text-text-muted font-medium">Find</th>
            <th className="text-center py-3 px-4 text-text-muted font-medium">Union</th>
            <th className="text-center py-3 px-4 text-text-muted font-medium">Worst Case</th>
            <th className="text-center py-3 px-4 text-text-muted font-medium">Amortized</th>
          </tr>
        </thead>
        <tbody>
          {complexityData.map((row, i) => (
            <motion.tr
              key={row.structure}
              initial={{ opacity: 0, x: -20 }}
              animate={{ opacity: 1, x: 0 }}
              transition={{ delay: i * 0.05 }}
              className="border-b border-white/5 hover:bg-white/5 transition-colors"
            >
              <td className="py-3 px-4 font-medium text-white">
                {row.structure}
                {row.structure.includes('Hybrid') && <span className="ml-1">🔥</span>}
              </td>
              <td className={`py-3 px-4 text-center font-mono text-xs ${getComplexityColor(row.find)}`}>
                {row.find}
              </td>
              <td className={`py-3 px-4 text-center font-mono text-xs ${getComplexityColor(row.union)}`}>
                {row.union}
              </td>
              <td className={`py-3 px-4 text-center font-mono text-xs ${getComplexityColor(row.worst)}`}>
                {row.worst}
              </td>
              <td className={`py-3 px-4 text-center font-mono text-xs ${getComplexityColor(row.amortized)}`}>
                {row.amortized}
              </td>
            </motion.tr>
          ))}
        </tbody>
      </table>
      <p className="text-xs text-text-muted mt-3">* amortized with cache hit rate ≥ 60%. α(N) = inverse Ackermann function.</p>
    </motion.div>
  );
}
