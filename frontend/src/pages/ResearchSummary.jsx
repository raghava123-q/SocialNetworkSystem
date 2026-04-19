import { motion } from 'framer-motion';
import { FileText, Trophy, AlertTriangle, CheckCircle, Download, Award, XCircle } from 'lucide-react';
import ComparisonTable from '../components/ComparisonTable';
import HybridHighlight from '../components/HybridHighlight';

const findings = [
  { icon: '💀', color: 'border-red-500/30 bg-red-500/5', title: 'Naive DSU: Catastrophic Failure', desc: '99,998 tree height on chain dataset. find(0) traverses all N nodes — O(N) per operation. 200K queries × 100K nodes = 20 billion steps.' },
  { icon: '📏', color: 'border-yellow-500/30 bg-yellow-500/5', title: 'Union by Rank: log₂(N) = 17', desc: 'Provably limits tree height to log₂(100,000) ≈ 17. A tree of rank r has ≥ 2^r nodes, guaranteeing logarithmic find.' },
  { icon: '🔥', color: 'border-purple-500/30 bg-purple-500/5', title: 'Hybrid DSU: 63.9% Cache Hit Rate', desc: 'Bloom filter + query cache achieves 2.76× speedup over plain DSU for repeated social network queries. Near O(1) amortized.' },
  { icon: '🐢', color: 'border-gray-500/30 bg-gray-500/5', title: 'BFS: 800× Slower Than DSU', desc: '200K queries × O(V+E) = 80B operations vs DSU\'s 200K × O(α(N)) = 800K operations. DSU dominates for query-heavy workloads.' },
];

const recommendations = [
  { icon: '🥇', label: 'Production', structure: 'Hybrid DSU', desc: 'Heavy queries, social graph workloads', color: 'text-yellow-400' },
  { icon: '🥈', label: 'Standard', structure: 'Rank + Path Compression DSU', desc: 'General connectivity, balanced performance', color: 'text-gray-300' },
  { icon: '🥉', label: 'Educational', structure: 'Union by Rank', desc: 'Clearly demonstrates log bound', color: 'text-amber-700' },
  { icon: '❌', label: 'Avoid', structure: 'BFS for query-heavy, Naive for large N', desc: 'Catastrophic worst-case performance', color: 'text-red-400' },
];

export default function ResearchSummary() {
  return (
    <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8 space-y-8">
      {/* Header */}
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
      >
        <h1 className="text-2xl font-bold text-white flex items-center gap-2 mb-2">
          <FileText className="w-6 h-6 text-accent-cyan" />
          Research Summary
        </h1>
        <p className="text-sm text-text-muted">
          Key findings from empirical analysis of 8 connectivity data structures
        </p>
      </motion.div>

      {/* Abstract */}
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
        transition={{ delay: 0.1 }}
        className="glass-card p-6 border-l-4 border-accent-purple"
      >
        <div className="flex items-center justify-between mb-3">
          <h2 className="text-lg font-semibold text-white">Abstract</h2>
          <button
            onClick={() => navigator.clipboard.writeText(document.getElementById('abstract-text').innerText)}
            className="px-3 py-1 bg-white/5 rounded-lg text-xs text-text-muted hover:bg-white/10 transition-colors"
          >
            📋 Copy
          </button>
        </div>
        <p id="abstract-text" className="text-sm text-text-muted leading-relaxed">
          This paper presents a comprehensive empirical evaluation of eight connectivity data structures for real-time social network monitoring at scale. We benchmark Naive Union-Find, Union by Rank, Path Compression (three variants), Optimized DSU (rank + path), BFS/DFS graph traversal, AVL-augmented DSU, Linked List Union, and our novel Hybrid DSU architecture across five dataset topologies including 100,000 users and 300,000 friendships. Our Hybrid structure combines an Optimized DSU core with a Bloom filter pre-filter and an exact query cache, achieving a 63.9% cache hit rate and 2.76× speedup over plain DSU for repeated-query workloads characteristic of social networks. Experimental results demonstrate that the Optimized DSU achieves O(α(N)) amortized time per operation while BFS is empirically 800× slower for query-heavy workloads. The Naive structure exhibits catastrophic O(N) tree height on adversarial chain inputs, validating theoretical worst-case bounds.
        </p>
      </motion.div>

      {/* Key Findings */}
      <div className="grid md:grid-cols-2 gap-4">
        {findings.map((finding, i) => (
          <motion.div
            key={i}
            initial={{ opacity: 0, y: 20 }}
            animate={{ opacity: 1, y: 0 }}
            transition={{ delay: 0.2 + i * 0.1 }}
            className={`glass-card p-5 border ${finding.color}`}
          >
            <div className="flex items-start gap-3">
              <span className="text-2xl">{finding.icon}</span>
              <div>
                <h3 className="font-semibold text-white mb-1">{finding.title}</h3>
                <p className="text-xs text-text-muted leading-relaxed">{finding.desc}</p>
              </div>
            </div>
          </motion.div>
        ))}
      </div>

      {/* Complexity Table */}
      <ComparisonTable />

      {/* Hybrid Highlight */}
      <HybridHighlight />

      {/* Recommendations */}
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
        transition={{ delay: 0.5 }}
        className="glass-card p-6"
      >
        <h2 className="text-lg font-semibold text-white mb-4 flex items-center gap-2">
          <Award className="w-5 h-5 text-yellow-400" />
          Recommendations
        </h2>
        <div className="space-y-3">
          {recommendations.map((rec, i) => (
            <div key={i} className="flex items-center gap-4 p-3 bg-white/5 rounded-lg">
              <span className="text-xl">{rec.icon}</span>
              <div className="flex-1">
                <div className="flex items-center gap-2">
                  <span className={`text-sm font-semibold ${rec.color}`}>{rec.label}:</span>
                  <span className="text-sm text-white font-medium">{rec.structure}</span>
                </div>
                <p className="text-xs text-text-muted">{rec.desc}</p>
              </div>
            </div>
          ))}
        </div>
      </motion.div>

      {/* Download Paper */}
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
        transition={{ delay: 0.6 }}
        className="text-center"
      >
        <a
          href="/research_paper.md"
          download="Social_Network_Research_Paper.md"
          className="inline-flex items-center gap-2 px-6 py-3 bg-gradient-to-r from-purple-600 to-blue-600 rounded-xl text-white font-medium hover:shadow-xl hover:shadow-purple-500/20 transition-all cursor-pointer"
        >
          <Download className="w-5 h-5" />
          Download Full Research Paper (Markdown)
        </a>
      </motion.div>
    </div>
  );
}
