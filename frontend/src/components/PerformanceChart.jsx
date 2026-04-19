import { motion } from 'framer-motion';
import { BarChart, Bar, XAxis, YAxis, CartesianGrid, Tooltip, ResponsiveContainer, Legend, RadarChart, Radar, PolarGrid, PolarAngleAxis, PolarRadiusAxis, LineChart, Line, AreaChart, Area } from 'recharts';
import { structures, datasetNames } from '../data/mockResults';

const CustomTooltip = ({ active, payload, label }) => {
  if (!active || !payload) return null;
  return (
    <div className="glass-card p-3 text-sm border border-white/10">
      <p className="font-semibold text-white mb-1">{label}</p>
      {payload.map((p, i) => (
        <p key={i} style={{ color: p.color }} className="text-xs">
          {p.name}: {typeof p.value === 'number' ? p.value.toFixed(1) : p.value} ms
        </p>
      ))}
    </div>
  );
};

export function GroupedBarChart({ data, dataset }) {
  const chartData = data.map(d => ({
    name: d.name,
    Union: d.union,
    Find: d.find,
  }));

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Structure vs Performance — {dataset}</h3>
      <ResponsiveContainer width="100%" height={350}>
        <BarChart data={chartData} barCategoryGap="20%">
          <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.05)" />
          <XAxis dataKey="name" tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <YAxis tick={{ fill: '#94a3b8', fontSize: 11 }} scale="log" domain={['auto', 'auto']} allowDataOverflow />
          <Tooltip content={<CustomTooltip />} />
          <Legend wrapperStyle={{ color: '#94a3b8' }} />
          <Bar dataKey="Union" fill="#7c3aed" radius={[4, 4, 0, 0]} animationDuration={800} />
          <Bar dataKey="Find" fill="#2563eb" radius={[4, 4, 0, 0]} animationDuration={800} />
        </BarChart>
      </ResponsiveContainer>
    </motion.div>
  );
}

export function DatasetSeverityChart() {
  const chartData = datasetNames.map(ds => {
    const point = { dataset: ds };
    structures.forEach(s => {
      point[s.shortName] = s.datasets[ds]?.find || 0;
    });
    return point;
  });

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ delay: 0.1 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Dataset Severity vs Find Time</h3>
      <ResponsiveContainer width="100%" height={350}>
        <LineChart data={chartData}>
          <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.05)" />
          <XAxis dataKey="dataset" tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <YAxis tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <Tooltip content={<CustomTooltip />} />
          <Legend wrapperStyle={{ color: '#94a3b8' }} />
          {structures.map(s => (
            <Line
              key={s.shortName}
              type="monotone"
              dataKey={s.shortName}
              stroke={s.color}
              strokeWidth={2}
              dot={{ fill: s.color, r: 4 }}
              animationDuration={1200}
            />
          ))}
        </LineChart>
      </ResponsiveContainer>
    </motion.div>
  );
}

export function AmortizedAreaChart() {
  const steps = 10;
  const chartData = [];
  for (let i = 0; i <= steps; i++) {
    const ops = i * 30000;
    const point = { operations: `${(ops / 1000).toFixed(0)}K` };
    point['DSU'] = ops * 0.00004;
    point['Naive'] = ops * (0.00004 + ops * 0.0000000003);
    point['Hybrid'] = ops * 0.000015;
    point['BFS'] = ops * 0.03;
    chartData.push(point);
  }

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ delay: 0.2 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Amortized Cost Growth</h3>
      <ResponsiveContainer width="100%" height={350}>
        <AreaChart data={chartData}>
          <CartesianGrid strokeDasharray="3 3" stroke="rgba(255,255,255,0.05)" />
          <XAxis dataKey="operations" tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <YAxis tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <Tooltip content={<CustomTooltip />} />
          <Legend wrapperStyle={{ color: '#94a3b8' }} />
          <Area type="monotone" dataKey="Naive" stroke="#ef4444" fill="#ef4444" fillOpacity={0.1} animationDuration={1200} />
          <Area type="monotone" dataKey="DSU" stroke="#22c55e" fill="#22c55e" fillOpacity={0.1} animationDuration={1200} />
          <Area type="monotone" dataKey="Hybrid" stroke="#a855f7" fill="#a855f7" fillOpacity={0.15} animationDuration={1200} />
        </AreaChart>
      </ResponsiveContainer>
    </motion.div>
  );
}

export function MultiDimensionalRadar() {
  const radarData = [
    { axis: 'Speed', Naive: 10, Rank: 65, DSU: 90, Hybrid: 95, BFS: 5, LinkedList: 30 },
    { axis: 'Memory', Naive: 95, Rank: 90, DSU: 90, Hybrid: 60, BFS: 30, LinkedList: 70 },
    { axis: 'Scalability', Naive: 10, Rank: 70, DSU: 95, Hybrid: 95, BFS: 10, LinkedList: 40 },
    { axis: 'Worst-Case', Naive: 5, Rank: 75, DSU: 85, Hybrid: 85, BFS: 20, LinkedList: 25 },
    { axis: 'Simplicity', Naive: 95, Rank: 80, DSU: 70, Hybrid: 40, BFS: 90, LinkedList: 85 },
    { axis: 'Query Perf', Naive: 5, Rank: 60, DSU: 85, Hybrid: 98, BFS: 2, LinkedList: 95 },
  ];

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ delay: 0.3 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white">Multi-Dimensional Comparison</h3>
      <ResponsiveContainer width="100%" height={350}>
        <RadarChart data={radarData}>
          <PolarGrid stroke="rgba(255,255,255,0.1)" />
          <PolarAngleAxis dataKey="axis" tick={{ fill: '#94a3b8', fontSize: 11 }} />
          <PolarRadiusAxis angle={30} domain={[0, 100]} tick={false} />
          <Radar name="DSU" dataKey="DSU" stroke="#22c55e" fill="#22c55e" fillOpacity={0.15} />
          <Radar name="Hybrid" dataKey="Hybrid" stroke="#a855f7" fill="#a855f7" fillOpacity={0.15} />
          <Radar name="Naive" dataKey="Naive" stroke="#ef4444" fill="#ef4444" fillOpacity={0.05} />
          <Radar name="BFS" dataKey="BFS" stroke="#64748b" fill="#64748b" fillOpacity={0.05} />
          <Legend wrapperStyle={{ color: '#94a3b8' }} />
        </RadarChart>
      </ResponsiveContainer>
    </motion.div>
  );
}

export default function PerformanceChart({ data, dataset }) {
  return <GroupedBarChart data={data} dataset={dataset} />;
}
