import { useState, useEffect } from 'react';
import { motion, AnimatePresence } from 'framer-motion';

const operations = [
  { op: 'unite(1,2)', pairs: [[1,2]] },
  { op: 'unite(2,3)', pairs: [[1,2],[2,3]] },
  { op: 'unite(3,4)', pairs: [[1,2],[2,3],[3,4]] },
  { op: 'unite(4,5)', pairs: [[1,2],[2,3],[3,4],[4,5]] },
  { op: 'unite(5,6)', pairs: [[1,2],[2,3],[3,4],[4,5],[5,6]] },
  { op: 'unite(6,7)', pairs: [[1,2],[2,3],[3,4],[4,5],[5,6],[6,7]] },
];

function buildTreeNaive(step) {
  const nodes = [];
  for (let i = 1; i <= Math.min(step + 2, 8); i++) nodes.push(i);
  const edges = [];
  for (let i = 0; i < Math.min(step, operations.length); i++) {
    edges.push({ from: operations[i].pairs[i][0], to: operations[i].pairs[i][1] });
  }
  return { nodes, edges, height: step };
}

function TreeVisualization({ title, nodes, parentMap, color, height }) {
  const levels = {};
  nodes.forEach(n => {
    const depth = getDepth(n, parentMap);
    if (!levels[depth]) levels[depth] = [];
    levels[depth].push(n);
  });

  function getDepth(node, pm) {
    let d = 0;
    let current = node;
    while (pm[current] !== undefined && pm[current] !== current) {
      current = pm[current];
      d++;
      if (d > 10) break;
    }
    return d;
  }

  const maxLevel = Math.max(...Object.keys(levels).map(Number), 0);

  return (
    <div className="text-center">
      <div className="text-xs font-medium text-text-muted mb-2">{title}</div>
      <div className="bg-black/30 rounded-lg p-3 min-h-[160px] flex flex-col items-center justify-start gap-1">
        {Array.from({ length: maxLevel + 1 }, (_, level) => (
          <div key={level} className="flex gap-2 justify-center">
            {(levels[level] || []).map(node => (
              <motion.div
                key={node}
                initial={{ scale: 0 }}
                animate={{ scale: 1 }}
                transition={{ delay: node * 0.1 }}
                className="w-7 h-7 rounded-full flex items-center justify-center text-[10px] font-bold border-2"
                style={{ backgroundColor: `${color}20`, borderColor: color, color: color }}
              >
                {node}
              </motion.div>
            ))}
          </div>
        ))}
      </div>
      <div className="text-xs text-text-muted mt-1">Height: <b className="text-white">{height}</b></div>
    </div>
  );
}

export default function TreeHeightChart() {
  const [step, setStep] = useState(0);
  const [speed, setSpeed] = useState(1);
  const [playing, setPlaying] = useState(false);

  useEffect(() => {
    if (!playing) return;
    const interval = setInterval(() => {
      setStep(s => {
        if (s >= operations.length - 1) {
          setPlaying(false);
          return s;
        }
        return s + 1;
      });
    }, 800 / speed);
    return () => clearInterval(interval);
  }, [playing, speed]);

  // Build parent maps for each structure type
  const naiveParent = {};
  const rankParent = {};
  const pathParent = {};
  const optParent = {};

  // Initialize
  for (let i = 1; i <= 8; i++) {
    naiveParent[i] = i;
    rankParent[i] = i;
    pathParent[i] = i;
    optParent[i] = i;
  }

  // Apply operations up to current step
  for (let s = 0; s <= step && s < operations.length; s++) {
    const [a, b] = operations[s].pairs[s];
    // Naive: always attach b under a's root chain
    naiveParent[b] = a;
    // Rank: balanced merge
    rankParent[b] = 1;
    // Path: compressed
    pathParent[b] = 1;
    // Optimized: compressed
    optParent[b] = 1;
  }

  const nodes = [];
  for (let i = 1; i <= Math.min(step + 2, 8); i++) nodes.push(i);

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-6"
    >
      <div className="flex items-center justify-between mb-4">
        <h3 className="text-lg font-semibold text-white">Tree Height Visualizer</h3>
        <div className="flex items-center gap-3">
          <select
            value={speed}
            onChange={e => setSpeed(Number(e.target.value))}
            className="bg-white/5 border border-white/10 rounded px-2 py-1 text-xs text-white"
          >
            <option value={0.25} className="bg-gray-900">0.25x</option>
            <option value={0.5} className="bg-gray-900">0.5x</option>
            <option value={1} className="bg-gray-900">1x</option>
            <option value={2} className="bg-gray-900">2x</option>
            <option value={4} className="bg-gray-900">4x</option>
          </select>
          <button
            onClick={() => { setStep(0); setPlaying(true); }}
            className="px-3 py-1 bg-accent-purple rounded-lg text-xs text-white hover:opacity-90"
          >
            ▶ Play
          </button>
          <button
            onClick={() => setPlaying(false)}
            className="px-3 py-1 bg-white/10 rounded-lg text-xs text-white hover:bg-white/20"
          >
            ⏸ Pause
          </button>
        </div>
      </div>

      {/* Step indicator */}
      <div className="mb-4 p-3 bg-white/5 rounded-lg">
        <div className="flex items-center justify-between text-xs text-text-muted mb-2">
          <span>Step {step + 1} / {operations.length}</span>
          <span className="font-mono text-accent-purple">{step < operations.length ? operations[step].op : 'Complete'}</span>
        </div>
        <div className="flex gap-1">
          {operations.map((_, i) => (
            <div
              key={i}
              onClick={() => { setStep(i); setPlaying(false); }}
              className={`h-1.5 flex-1 rounded-full cursor-pointer transition-colors ${
                i <= step ? 'bg-accent-purple' : 'bg-white/10'
              }`}
            />
          ))}
        </div>
      </div>

      {/* 4 tree visualizations */}
      <div className="grid grid-cols-2 md:grid-cols-4 gap-4">
        <TreeVisualization
          title="NAIVE"
          nodes={nodes}
          parentMap={naiveParent}
          color="#ef4444"
          height={step}
        />
        <TreeVisualization
          title="RANK ONLY"
          nodes={nodes}
          parentMap={rankParent}
          color="#f97316"
          height={Math.min(Math.ceil(Math.log2(step + 1)), 3)}
        />
        <TreeVisualization
          title="PATH COMP"
          nodes={nodes}
          parentMap={pathParent}
          color="#eab308"
          height={step > 0 ? 1 : 0}
        />
        <TreeVisualization
          title="OPTIMIZED"
          nodes={nodes}
          parentMap={optParent}
          color="#22c55e"
          height={step > 0 ? 1 : 0}
        />
      </div>
    </motion.div>
  );
}
