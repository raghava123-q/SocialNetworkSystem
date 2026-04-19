import { useState } from 'react';
import { motion, AnimatePresence } from 'framer-motion';
import { Search, Check, X, Users } from 'lucide-react';
import { structures } from '../data/mockResults';
import { api } from '../services/api';

export default function QuerySimulator() {
  const [userA, setUserA] = useState('');
  const [userB, setUserB] = useState('');
  const [selectedStructure, setSelectedStructure] = useState(structures[3].name);
  const [result, setResult] = useState(null);
  const [communityUserId, setCommunityUserId] = useState('');
  const [communityResult, setCommunityResult] = useState(null);
  const [loading, setLoading] = useState(false);

  const checkConnection = async () => {
    if (!userA || !userB) return;
    setLoading(true);
    const res = await api.checkConnection(parseInt(userA), parseInt(userB), selectedStructure);
    setResult(res);
    setLoading(false);
  };

  const analyzeCommunity = async () => {
    if (!communityUserId) return;
    setLoading(true);
    const res = await api.analyzeCommunity(parseInt(communityUserId));
    setCommunityResult(res);
    setLoading(false);
  };

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      className="glass-card p-6"
    >
      <h3 className="text-lg font-semibold mb-4 text-white flex items-center gap-2">
        <Search className="w-5 h-5 text-accent-purple" />
        Query Simulator
      </h3>

      <div className="space-y-4">
        {/* Connection Check */}
        <div className="p-4 bg-white/5 rounded-lg space-y-3">
          <div className="flex gap-3 items-end flex-wrap">
            <div>
              <label className="text-xs text-text-muted block mb-1">User A ID</label>
              <input
                type="number"
                value={userA}
                onChange={e => setUserA(e.target.value)}
                placeholder="e.g. 1247"
                className="bg-white/5 border border-white/10 rounded-lg px-3 py-2 text-sm text-white w-28 focus:outline-none focus:border-accent-purple"
              />
            </div>
            <div>
              <label className="text-xs text-text-muted block mb-1">User B ID</label>
              <input
                type="number"
                value={userB}
                onChange={e => setUserB(e.target.value)}
                placeholder="e.g. 8832"
                className="bg-white/5 border border-white/10 rounded-lg px-3 py-2 text-sm text-white w-28 focus:outline-none focus:border-accent-purple"
              />
            </div>
            <div>
              <label className="text-xs text-text-muted block mb-1">Structure</label>
              <select
                value={selectedStructure}
                onChange={e => setSelectedStructure(e.target.value)}
                className="bg-white/5 border border-white/10 rounded-lg px-3 py-2 text-sm text-white focus:outline-none focus:border-accent-purple"
              >
                {structures.map(s => (
                  <option key={s.name} value={s.name} className="bg-gray-900">{s.shortName}</option>
                ))}
              </select>
            </div>
            <button
              onClick={checkConnection}
              disabled={loading}
              className="px-4 py-2 bg-gradient-to-r from-purple-600 to-blue-600 rounded-lg text-sm font-medium text-white hover:opacity-90 transition-opacity disabled:opacity-50"
            >
              🔍 Check
            </button>
          </div>

          <AnimatePresence>
            {result && (
              <motion.div
                initial={{ opacity: 0, scale: 0.95 }}
                animate={{ opacity: 1, scale: 1 }}
                exit={{ opacity: 0 }}
                className={`p-4 rounded-lg border ${
                  result.connected
                    ? 'bg-green-500/10 border-green-500/30'
                    : 'bg-red-500/10 border-red-500/30'
                }`}
              >
                <div className="flex items-center gap-2 text-lg font-bold mb-2">
                  {result.connected ? (
                    <><Check className="w-6 h-6 text-green-400" /> <span className="text-green-400">CONNECTED</span></>
                  ) : (
                    <><X className="w-6 h-6 text-red-400" /> <span className="text-red-400">NOT CONNECTED</span></>
                  )}
                </div>
                <div className="grid grid-cols-2 gap-2 text-xs text-text-muted">
                  <span>Component Size: <b className="text-white">{result.componentSizeA?.toLocaleString()}</b></span>
                  <span>Find Time: <b className="text-white">{result.findTime?.toFixed(3)} ms</b></span>
                  <span>Path Length: <b className="text-white">{result.pathLength}</b></span>
                </div>
              </motion.div>
            )}
          </AnimatePresence>
        </div>

        {/* Community Analysis */}
        <div className="p-4 bg-white/5 rounded-lg space-y-3">
          <div className="flex gap-3 items-end">
            <div>
              <label className="text-xs text-text-muted block mb-1">User ID</label>
              <input
                type="number"
                value={communityUserId}
                onChange={e => setCommunityUserId(e.target.value)}
                placeholder="e.g. 42000"
                className="bg-white/5 border border-white/10 rounded-lg px-3 py-2 text-sm text-white w-28 focus:outline-none focus:border-accent-purple"
              />
            </div>
            <button
              onClick={analyzeCommunity}
              disabled={loading}
              className="px-4 py-2 bg-gradient-to-r from-cyan-600 to-blue-600 rounded-lg text-sm font-medium text-white hover:opacity-90 transition-opacity disabled:opacity-50"
            >
              📊 Analyze Community
            </button>
          </div>

          <AnimatePresence>
            {communityResult && (
              <motion.div
                initial={{ opacity: 0, y: 10 }}
                animate={{ opacity: 1, y: 0 }}
                exit={{ opacity: 0 }}
                className="p-4 rounded-lg bg-cyan-500/10 border border-cyan-500/30"
              >
                <div className="flex items-center gap-2 mb-2">
                  <Users className="w-5 h-5 text-cyan-400" />
                  <span className="font-semibold text-white">Community Analysis</span>
                </div>
                <div className="grid grid-cols-2 gap-2 text-xs text-text-muted">
                  <span>Component Size: <b className="text-white">{communityResult.componentSize?.toLocaleString()}</b></span>
                  <span>Est. Friends: <b className="text-white">{communityResult.estimatedFriends?.toLocaleString()}</b></span>
                  <span>Network Rank: <b className="text-white">#{communityResult.networkRank}</b></span>
                  <span>% of Network: <b className="text-white">{communityResult.percentOfNetwork}%</b></span>
                </div>
              </motion.div>
            )}
          </AnimatePresence>
        </div>
      </div>
    </motion.div>
  );
}
