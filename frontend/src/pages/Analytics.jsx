import { motion } from 'framer-motion';
import { useBenchmarkData } from '../hooks/useBenchmarkData';
import PerformanceChart, { DatasetSeverityChart, AmortizedAreaChart, MultiDimensionalRadar } from '../components/PerformanceChart';
import QuerySimulator from '../components/QuerySimulator';
import TreeHeightChart from '../components/TreeHeightChart';
import PathCompressionDemo from '../components/PathCompressionDemo';
import ExportButton from '../components/ExportButton';
import { Layers, BarChart3, Activity, Cpu } from 'lucide-react';

const datasetIcons = {
  Random: '🎲',
  Chain: '⛓️',
  Star: '⭐',
  Queries: '🔍',
  Mixed: '🔀',
};

export default function Analytics() {
  const { selectedDataset, setSelectedDataset, currentData, datasets } = useBenchmarkData();

  return (
    <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8">
      <div className="flex flex-col lg:flex-row gap-8">
        {/* Sidebar */}
        <motion.aside
          initial={{ opacity: 0, x: -20 }}
          animate={{ opacity: 1, x: 0 }}
          className="lg:w-64 flex-shrink-0"
        >
          <div className="glass-card p-4 sticky top-20">
            <h3 className="text-sm font-semibold text-white mb-3 flex items-center gap-2">
              <Layers className="w-4 h-4 text-accent-purple" />
              Dataset Selector
            </h3>
            <div className="space-y-1">
              {datasets.map(ds => (
                <button
                  key={ds}
                  onClick={() => setSelectedDataset(ds)}
                  className={`w-full text-left px-3 py-2 rounded-lg text-sm transition-all flex items-center gap-2 ${
                    selectedDataset === ds
                      ? 'bg-accent-purple/20 text-white border border-accent-purple/30'
                      : 'text-text-muted hover:bg-white/5 hover:text-white'
                  }`}
                >
                  <span>{datasetIcons[ds]}</span>
                  {ds}
                </button>
              ))}
            </div>

            <div className="border-t border-white/5 mt-4 pt-4">
              <ExportButton />
            </div>
          </div>
        </motion.aside>

        {/* Main content */}
        <div className="flex-1 space-y-6">
          <motion.div
            initial={{ opacity: 0, y: 20 }}
            animate={{ opacity: 1, y: 0 }}
            className="flex items-center justify-between"
          >
            <div>
              <h1 className="text-2xl font-bold text-white flex items-center gap-2">
                <BarChart3 className="w-6 h-6 text-accent-purple" />
                Analytics Dashboard
              </h1>
              <p className="text-sm text-text-muted mt-1">
                Viewing: <span className="text-white font-medium">{datasetIcons[selectedDataset]} {selectedDataset}</span> dataset
              </p>
            </div>
          </motion.div>

          {/* Charts 2×2 grid */}
          <div className="grid md:grid-cols-2 gap-6">
            <PerformanceChart data={currentData} dataset={selectedDataset} />
            <DatasetSeverityChart />
            <AmortizedAreaChart />
            <MultiDimensionalRadar />
          </div>

          {/* Tree Height Visualizer */}
          <TreeHeightChart />

          {/* Path Compression Demo */}
          <PathCompressionDemo />

          {/* Query Simulator */}
          <QuerySimulator />
        </div>
      </div>
    </div>
  );
}
