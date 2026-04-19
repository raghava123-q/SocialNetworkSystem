import { useState } from 'react';
import { motion } from 'framer-motion';

const steps = [
  { label: 'Initial State', nodes: [1,2,3,4,5], parents: {1:1,2:2,3:3,4:4,5:5}, desc: 'Each node is its own root.' },
  { label: 'After unite(1,2) + unite(2,3)', nodes: [1,2,3,4,5], parents: {1:1,2:1,3:2,4:4,5:5}, desc: 'Chain: 3→2→1. Height grows.' },
  { label: 'Before find(3)', nodes: [1,2,3,4,5], parents: {1:1,2:1,3:2,4:4,5:5}, desc: 'find(3) must traverse 3→2→1.' },
  { label: 'After find(3) with Path Compression', nodes: [1,2,3,4,5], parents: {1:1,2:1,3:1,4:4,5:5}, desc: '3 now points directly to root 1! Path flattened.' },
  { label: 'After unite(4,5) + unite(1,4)', nodes: [1,2,3,4,5], parents: {1:1,2:1,3:1,4:1,5:4}, desc: 'All nodes near root after compression.' },
  { label: 'Final: find(5) compresses', nodes: [1,2,3,4,5], parents: {1:1,2:1,3:1,4:1,5:1}, desc: '5 now points directly to root 1. All paths flat!' },
];

export default function PathCompressionDemo() {
  const [currentStep, setCurrentStep] = useState(0);
  const step = steps[currentStep];

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Path Compression Demo</h3>

      {/* Step controls */}
      <div className="flex gap-2 mb-4 flex-wrap">
        {steps.map((s, i) => (
          <button
            key={i}
            onClick={() => setCurrentStep(i)}
            className={`px-3 py-1 rounded-lg text-xs transition-all ${
              i === currentStep
                ? 'bg-accent-purple text-white'
                : 'bg-white/5 text-text-muted hover:bg-white/10'
            }`}
          >
            Step {i + 1}
          </button>
        ))}
      </div>

      {/* Current step info */}
      <div className="bg-white/5 rounded-lg p-3 mb-4">
        <div className="text-sm font-medium text-accent-purple mb-1">{step.label}</div>
        <div className="text-xs text-text-muted">{step.desc}</div>
      </div>

      {/* Visual representation */}
      <div className="flex items-center justify-center gap-6 py-4">
        {step.nodes.map(node => {
          const parent = step.parents[node];
          const isRoot = parent === node;

          return (
            <div key={node} className="flex flex-col items-center relative">
              <motion.div
                layout
                className={`w-10 h-10 rounded-full flex items-center justify-center text-sm font-bold border-2 ${
                  isRoot
                    ? 'bg-green-500/20 border-green-500 text-green-400'
                    : 'bg-purple-500/20 border-purple-500 text-purple-400'
                }`}
              >
                {node}
              </motion.div>
              {!isRoot && (
                <div className="text-[10px] text-text-muted mt-1">
                  → {parent}
                </div>
              )}
              {isRoot && (
                <div className="text-[10px] text-green-400 mt-1 font-medium">ROOT</div>
              )}
            </div>
          );
        })}
      </div>

      {/* Parent array */}
      <div className="mt-4 bg-black/30 rounded-lg p-3">
        <div className="text-xs text-text-muted mb-2 font-mono">parent[] array:</div>
        <div className="flex gap-4 font-mono text-xs">
          {step.nodes.map(n => (
            <div key={n} className="text-center">
              <div className="text-text-muted">p[{n}]</div>
              <div className={`font-bold ${step.parents[n] === n ? 'text-green-400' : 'text-purple-400'}`}>
                {step.parents[n]}
              </div>
            </div>
          ))}
        </div>
      </div>
    </motion.div>
  );
}
