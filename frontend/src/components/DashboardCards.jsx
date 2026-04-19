import { motion } from 'framer-motion';
import { useAnimatedCounter } from '../hooks/useAnimatedCounter';

const cardVariants = {
  hidden: { opacity: 0, y: 20 },
  visible: (i) => ({
    opacity: 1,
    y: 0,
    transition: { delay: i * 0.1, duration: 0.5, ease: 'easeOut' },
  }),
};

function StatCard({ icon, label, value, suffix = '', color, index }) {
  const numericValue = typeof value === 'number' ? value : parseFloat(value) || 0;
  const { count, ref } = useAnimatedCounter(numericValue, 1500);

  return (
    <motion.div
      ref={ref}
      custom={index}
      variants={cardVariants}
      initial="hidden"
      animate="visible"
      whileHover={{ scale: 1.03, y: -4 }}
      className="glass-card p-5 cursor-default group"
    >
      <div className="flex items-start justify-between mb-3">
        <span className="text-2xl">{icon}</span>
        <div className={`w-2 h-2 rounded-full ${color} animate-pulse`} />
      </div>
      <div className="text-2xl font-bold text-white mb-1">
        {typeof value === 'number' ? count.toLocaleString() : value}
        <span className="text-sm font-normal text-text-muted ml-1">{suffix}</span>
      </div>
      <div className="text-sm text-text-muted">{label}</div>
    </motion.div>
  );
}

export default function DashboardCards({ stats }) {
  const cards = [
    { icon: '👥', label: 'Total Users', value: stats.totalUsers, color: 'bg-blue-500' },
    { icon: '🤝', label: 'Friendships', value: stats.totalFriendships, color: 'bg-green-500' },
    { icon: '🔗', label: 'Communities', value: stats.totalComponents, color: 'bg-purple-500' },
    { icon: '🏆', label: 'Best: Hybrid DSU', value: '2.76x', suffix: 'faster', color: 'bg-amber-500' },
    { icon: '💾', label: 'Peak Memory', value: '2.9', suffix: 'MB', color: 'bg-cyan-500' },
    { icon: '⚡', label: 'Fastest Find', value: '3.1', suffix: 'ms', color: 'bg-rose-500' },
  ];

  return (
    <div className="grid grid-cols-2 md:grid-cols-3 lg:grid-cols-6 gap-4">
      {cards.map((card, i) => (
        <StatCard key={card.label} {...card} index={i} />
      ))}
    </div>
  );
}
