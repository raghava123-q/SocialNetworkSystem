import { useState, useEffect, useRef, useCallback } from 'react';
import { motion } from 'framer-motion';

const COLORS = [
  '#7c3aed', '#2563eb', '#06b6d4', '#22c55e', '#f59e0b',
  '#ef4444', '#ec4899', '#8b5cf6', '#14b8a6', '#f97316',
  '#6366f1', '#84cc16', '#e11d48', '#0ea5e9', '#a855f7',
  '#10b981', '#f43f5e', '#3b82f6', '#eab308', '#64748b'
];

function generateNodes(count, topology) {
  const nodes = [];
  const edges = [];

  for (let i = 0; i < count; i++) {
    nodes.push({
      id: i,
      x: 100 + Math.random() * 600,
      y: 80 + Math.random() * 340,
      vx: 0, vy: 0,
      component: 0,
      degree: 0,
    });
  }

  if (topology === 'chain') {
    for (let i = 0; i < count - 1; i++) {
      edges.push({ source: i, target: i + 1 });
      nodes[i].degree++;
      nodes[i + 1].degree++;
    }
  } else if (topology === 'star') {
    for (let i = 1; i < count; i++) {
      edges.push({ source: 0, target: i });
      nodes[0].degree++;
      nodes[i].degree++;
    }
  } else {
    const edgeCount = Math.floor(count * 1.4);
    for (let i = 0; i < edgeCount; i++) {
      const s = Math.floor(Math.random() * count);
      let t = Math.floor(Math.random() * count);
      if (s !== t) {
        edges.push({ source: s, target: t });
        nodes[s].degree++;
        nodes[t].degree++;
      }
    }
  }

  // Simple component assignment via BFS
  const visited = new Set();
  let componentId = 0;
  const adj = Array.from({ length: count }, () => []);
  edges.forEach(e => {
    adj[e.source].push(e.target);
    adj[e.target].push(e.source);
  });

  for (let i = 0; i < count; i++) {
    if (visited.has(i)) continue;
    const queue = [i];
    visited.add(i);
    while (queue.length) {
      const node = queue.shift();
      nodes[node].component = componentId;
      for (const neighbor of adj[node]) {
        if (!visited.has(neighbor)) {
          visited.add(neighbor);
          queue.push(neighbor);
        }
      }
    }
    componentId++;
  }

  return { nodes, edges };
}

export default function TopologyVisualizer() {
  const [topology, setTopology] = useState('random');
  const [graph, setGraph] = useState(() => generateNodes(80, 'random'));
  const [hoveredNode, setHoveredNode] = useState(null);
  const animRef = useRef(null);
  const svgRef = useRef(null);

  useEffect(() => {
    setGraph(generateNodes(topology === 'chain' ? 40 : 80, topology));
  }, [topology]);

  useEffect(() => {
    const { nodes, edges } = graph;
    const adj = Array.from({ length: nodes.length }, () => []);
    edges.forEach(e => {
      adj[e.source].push(e.target);
      adj[e.target].push(e.source);
    });

    let frame = 0;
    const simulate = () => {
      if (frame++ > 300) return;
      const alpha = Math.max(0.001, 0.1 * Math.pow(0.99, frame));

      for (let i = 0; i < nodes.length; i++) {
        for (let j = i + 1; j < nodes.length; j++) {
          const dx = nodes[j].x - nodes[i].x;
          const dy = nodes[j].y - nodes[i].y;
          const dist = Math.max(Math.sqrt(dx * dx + dy * dy), 1);
          const force = 800 / (dist * dist);
          const fx = (dx / dist) * force * alpha;
          const fy = (dy / dist) * force * alpha;
          nodes[i].vx -= fx;
          nodes[i].vy -= fy;
          nodes[j].vx += fx;
          nodes[j].vy += fy;
        }
      }

      edges.forEach(e => {
        const dx = nodes[e.target].x - nodes[e.source].x;
        const dy = nodes[e.target].y - nodes[e.source].y;
        const dist = Math.sqrt(dx * dx + dy * dy);
        const force = (dist - 60) * 0.01 * alpha;
        const fx = (dx / Math.max(dist, 1)) * force;
        const fy = (dy / Math.max(dist, 1)) * force;
        nodes[e.source].vx += fx;
        nodes[e.source].vy += fy;
        nodes[e.target].vx -= fx;
        nodes[e.target].vy -= fy;
      });

      nodes.forEach(n => {
        n.vx *= 0.9;
        n.vy *= 0.9;
        n.x = Math.max(20, Math.min(780, n.x + n.vx));
        n.y = Math.max(20, Math.min(480, n.y + n.vy));
      });

      setGraph(g => ({ ...g, nodes: [...nodes] }));
      animRef.current = requestAnimationFrame(simulate);
    };

    animRef.current = requestAnimationFrame(simulate);
    return () => cancelAnimationFrame(animRef.current);
  }, [topology]);

  return (
    <motion.div
      initial={{ opacity: 0 }}
      animate={{ opacity: 1 }}
      className="glass-card p-6"
    >
      <div className="flex items-center justify-between mb-4">
        <h3 className="text-lg font-semibold text-white">Network Topology</h3>
        <div className="flex gap-2">
          {['random', 'chain', 'star'].map(t => (
            <button
              key={t}
              onClick={() => setTopology(t)}
              className={`px-3 py-1.5 rounded-lg text-xs font-medium transition-all
                ${topology === t
                  ? 'bg-accent-purple text-white'
                  : 'bg-white/5 text-text-muted hover:bg-white/10'
                }`}
            >
              {t === 'random' ? '🎲 Random' : t === 'chain' ? '⛓️ Chain' : '⭐ Star'}
            </button>
          ))}
        </div>
      </div>

      <svg ref={svgRef} viewBox="0 0 800 500" className="w-full h-[400px] bg-black/30 rounded-lg">
        {graph.edges.map((e, i) => (
          <line
            key={i}
            x1={graph.nodes[e.source]?.x || 0}
            y1={graph.nodes[e.source]?.y || 0}
            x2={graph.nodes[e.target]?.x || 0}
            y2={graph.nodes[e.target]?.y || 0}
            stroke="rgba(124, 58, 237, 0.2)"
            strokeWidth={1}
          />
        ))}
        {graph.nodes.map((node, i) => (
          <g key={i}>
            <circle
              cx={node.x}
              cy={node.y}
              r={Math.max(3, Math.min(8, node.degree + 2))}
              fill={COLORS[node.component % COLORS.length]}
              opacity={hoveredNode === i ? 1 : 0.7}
              stroke={hoveredNode === i ? '#fff' : 'none'}
              strokeWidth={2}
              onMouseEnter={() => setHoveredNode(i)}
              onMouseLeave={() => setHoveredNode(null)}
              className="cursor-pointer transition-all"
            />
            {hoveredNode === i && (
              <text x={node.x + 12} y={node.y - 8} fill="#f1f5f9" fontSize={10} fontFamily="Inter">
                Node {i} | Deg: {node.degree} | Comp: {node.component}
              </text>
            )}
          </g>
        ))}
      </svg>
    </motion.div>
  );
}
