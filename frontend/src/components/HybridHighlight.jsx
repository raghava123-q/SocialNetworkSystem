import { motion } from 'framer-motion';
import { hybridCacheStats } from '../data/mockResults';
import { Zap, Shield, Database, ArrowRight, TrendingUp } from 'lucide-react';
import { useState } from 'react';

const flowSteps = [
  { label: 'Query (a,b)', icon: '🔍', color: 'from-white/10 to-white/5' },
  { label: 'Bloom Filter', icon: '🛡️', color: 'from-purple-500/20 to-purple-500/10', result: 'NO → Return: NOT CONNECTED (O(1))' },
  { label: 'Hash Cache', icon: '💾', color: 'from-blue-500/20 to-blue-500/10', result: 'HIT → Return cached result (O(1))' },
  { label: 'Optimized DSU', icon: '⚡', color: 'from-green-500/20 to-green-500/10', result: 'Cache result → Return (O(α(N)))' },
];

const accordionItems = [
  {
    title: 'Why social networks have query locality',
    content: 'Social networks follow power-law degree distributions. 80% of queries involve 20% of popular users (celebrities, influencers). This means the same user pairs are queried repeatedly, making caching highly effective.'
  },
  {
    title: 'How Bloom Filter works',
    content: 'A Bloom filter uses k=7 hash functions mapping to a 2MB (16M bit) array. For each insert, 7 bits are set. On lookup, all 7 bits are checked — if any is 0, the element is definitely absent. False positive rate: (1-e^(-kn/M))^k ≈ 0.08% for 300K elements.'
  },
  {
    title: 'Cache invalidation strategy',
    content: 'Uses lazy invalidation with generation counters per component root. When two components merge, the generation counter increments. Cached results for affected components become stale and are cleared on the next cache capacity check.'
  },
  {
    title: 'When Hybrid DOESN\'T help',
    content: 'First-time queries (cold cache) still fall through to DSU at O(α(N)). The Hybrid structure adds 2MB memory overhead for the Bloom filter. For one-shot batch operations with no repeated queries, plain DSU is more memory-efficient.'
  },
  {
    title: 'Database analogy',
    content: 'The Hybrid DSU mirrors database architecture: Bloom filter ≈ index existence check, Hash cache ≈ query result cache, DSU ≈ underlying data engine. This layered approach is used by systems like Cassandra, RocksDB, and PostgreSQL.'
  },
];

export default function HybridHighlight() {
  const [openAccordion, setOpenAccordion] = useState(null);

  const stats = [
    { label: 'Cache Hit Rate', value: hybridCacheStats.cacheHitRate, suffix: '%', max: 100, color: 'bg-purple-500' },
    { label: 'Bloom Negatives', value: hybridCacheStats.bloomTrueNegatives, suffix: ' saved', max: 200000, color: 'bg-blue-500' },
    { label: 'Speedup', value: hybridCacheStats.speedupVsDSU, suffix: 'x faster', max: 5, color: 'bg-green-500' },
  ];

  return (
    <motion.div
      initial={{ opacity: 0, y: 30 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-8 border border-purple-500/20 glow-purple"
    >
      <div className="flex items-center gap-3 mb-6">
        <div className="w-10 h-10 rounded-xl bg-gradient-to-br from-purple-500 to-pink-500 flex items-center justify-center">
          <Zap className="w-5 h-5 text-white" />
        </div>
        <div>
          <h2 className="text-xl font-bold gradient-text">Novel Contribution: Hybrid DSU Architecture</h2>
          <p className="text-sm text-text-muted">DSU + Bloom Filter + Query Cache → Near O(1) amortized</p>
        </div>
      </div>

      {/* Architecture Flow */}
      <div className="flex items-center gap-2 mb-8 overflow-x-auto pb-2">
        {flowSteps.map((step, i) => (
          <div key={i} className="flex items-center gap-2 flex-shrink-0">
            <motion.div
              initial={{ scale: 0 }}
              animate={{ scale: 1 }}
              transition={{ delay: i * 0.15 }}
              className={`p-3 rounded-xl bg-gradient-to-br ${step.color} border border-white/10 text-center min-w-[120px]`}
            >
              <div className="text-xl mb-1">{step.icon}</div>
              <div className="text-xs font-medium text-white">{step.label}</div>
              {step.result && (
                <div className="text-[10px] text-text-muted mt-1">{step.result}</div>
              )}
            </motion.div>
            {i < flowSteps.length - 1 && (
              <ArrowRight className="w-4 h-4 text-text-muted flex-shrink-0" />
            )}
          </div>
        ))}
      </div>

      {/* Animated Stats Bars */}
      <div className="space-y-4 mb-8">
        {stats.map((stat, i) => (
          <div key={stat.label} className="space-y-1">
            <div className="flex justify-between text-sm">
              <span className="text-text-muted">{stat.label}</span>
              <span className="font-semibold text-white">
                {typeof stat.value === 'number' ? stat.value.toLocaleString() : stat.value}{stat.suffix}
              </span>
            </div>
            <div className="h-2 bg-white/5 rounded-full overflow-hidden">
              <motion.div
                initial={{ width: 0 }}
                animate={{ width: `${Math.min((stat.value / stat.max) * 100, 100)}%` }}
                transition={{ delay: 0.3 + i * 0.2, duration: 1, ease: 'easeOut' }}
                className={`h-full ${stat.color} rounded-full`}
              />
            </div>
          </div>
        ))}
      </div>

      {/* Accordion */}
      <div className="space-y-2">
        {accordionItems.map((item, i) => (
          <div key={i} className="border border-white/5 rounded-lg overflow-hidden">
            <button
              onClick={() => setOpenAccordion(openAccordion === i ? null : i)}
              className="w-full px-4 py-3 flex items-center justify-between text-sm font-medium text-white hover:bg-white/5 transition-colors"
            >
              <span>▶ {item.title}</span>
              <motion.span
                animate={{ rotate: openAccordion === i ? 90 : 0 }}
                className="text-text-muted"
              >
                ▶
              </motion.span>
            </button>
            <motion.div
              initial={false}
              animate={{ height: openAccordion === i ? 'auto' : 0, opacity: openAccordion === i ? 1 : 0 }}
              className="overflow-hidden"
            >
              <p className="px-4 pb-3 text-xs text-text-muted leading-relaxed">{item.content}</p>
            </motion.div>
          </div>
        ))}
      </div>
    </motion.div>
  );
}
