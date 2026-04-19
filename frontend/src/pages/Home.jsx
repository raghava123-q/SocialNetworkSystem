import { motion } from 'framer-motion';
import { Link } from 'react-router-dom';
import { BarChart3, Network, FileText, ArrowRight, Zap } from 'lucide-react';
import DashboardCards from '../components/DashboardCards';
import { networkStats, structures } from '../data/mockResults';
import { BarChart, Bar, XAxis, YAxis, Tooltip, ResponsiveContainer, Cell } from 'recharts';

const navCards = [
  { path: '/analytics', icon: BarChart3, title: 'Analytics Dashboard', desc: 'Interactive charts comparing all 8 structures', gradient: 'from-purple-500 to-indigo-500' },
  { path: '/network', icon: Network, title: 'Network Graph', desc: 'Force-directed graph with topology switching', gradient: 'from-blue-500 to-cyan-500' },
  { path: '/research', icon: FileText, title: 'Research Summary', desc: 'Key findings and publication-ready analysis', gradient: 'from-emerald-500 to-teal-500' },
];

const CustomTooltip = ({ active, payload }) => {
  if (!active || !payload?.[0]) return null;
  return (
    <div className="glass-card p-2 text-xs border border-white/10">
      <p className="font-semibold text-white">{payload[0].payload.fullName}</p>
      <p className="text-text-muted">Find: {payload[0].value.toFixed(1)} ms</p>
    </div>
  );
};

export default function Home() {
  const chartData = structures.map(s => ({
    name: s.shortName,
    fullName: s.name,
    find: s.datasets.Random.find,
    color: s.color,
  }));

  return (
    <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8">
      {/* Hero */}
      <motion.div
        initial={{ opacity: 0, y: 30 }}
        animate={{ opacity: 1, y: 0 }}
        className="text-center mb-12"
      >
        <motion.div
          initial={{ scale: 0 }}
          animate={{ scale: 1 }}
          transition={{ delay: 0.2, type: 'spring' }}
          className="inline-block mb-4"
        >
          <div className="w-16 h-16 mx-auto rounded-2xl bg-gradient-to-br from-purple-500 via-indigo-500 to-blue-500 flex items-center justify-center shadow-xl shadow-purple-500/30">
            <Zap className="w-8 h-8 text-white" />
          </div>
        </motion.div>
        <h1 className="text-4xl md:text-5xl font-black mb-3">
          <span className="gradient-text">Real-Time Social Network</span>
          <br />
          <span className="text-white">Connectivity Monitor</span>
        </h1>
        <p className="text-text-muted text-lg max-w-2xl mx-auto">
          <span className="text-white font-semibold">100K</span> users ·{' '}
          <span className="text-white font-semibold">300K</span> friendships ·{' '}
          <span className="text-white font-semibold">8</span> data structures compared
        </p>
      </motion.div>

      {/* Stat Cards */}
      <div className="mb-12">
        <DashboardCards stats={networkStats} />
      </div>

      {/* Quick Find Time Comparison */}
      <motion.div
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
        transition={{ delay: 0.3 }}
        className="glass-card p-6 mb-12"
      >
        <h2 className="text-lg font-semibold text-white mb-4">Find Time Comparison (Random Dataset)</h2>
        <ResponsiveContainer width="100%" height={250}>
          <BarChart data={chartData} layout="vertical" barSize={20}>
            <XAxis type="number" tick={{ fill: '#94a3b8', fontSize: 11 }} />
            <YAxis type="category" dataKey="name" tick={{ fill: '#94a3b8', fontSize: 11 }} width={80} />
            <Tooltip content={<CustomTooltip />} />
            <Bar dataKey="find" radius={[0, 6, 6, 0]} animationDuration={1200}>
              {chartData.map((entry, i) => (
                <Cell key={i} fill={entry.color} />
              ))}
            </Bar>
          </BarChart>
        </ResponsiveContainer>
      </motion.div>

      {/* Navigation Cards */}
      <div className="grid md:grid-cols-3 gap-6">
        {navCards.map((card, i) => {
          const Icon = card.icon;
          return (
            <motion.div
              key={card.path}
              initial={{ opacity: 0, y: 20 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ delay: 0.4 + i * 0.1 }}
            >
              <Link
                to={card.path}
                className="block glass-card p-6 group hover:border-purple-500/30 transition-all"
              >
                <div className={`w-12 h-12 rounded-xl bg-gradient-to-br ${card.gradient} flex items-center justify-center mb-4 group-hover:scale-110 transition-transform`}>
                  <Icon className="w-6 h-6 text-white" />
                </div>
                <h3 className="text-lg font-semibold text-white mb-1">{card.title}</h3>
                <p className="text-sm text-text-muted mb-3">{card.desc}</p>
                <div className="flex items-center gap-1 text-sm text-accent-purple font-medium group-hover:gap-2 transition-all">
                  Explore <ArrowRight className="w-4 h-4" />
                </div>
              </Link>
            </motion.div>
          );
        })}
      </div>
    </div>
  );
}
