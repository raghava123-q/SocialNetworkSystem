import { useState, useMemo } from 'react';
import { structures, datasetNames } from '../data/mockResults';

export function useBenchmarkData() {
  const [selectedDataset, setSelectedDataset] = useState('Random');
  const [selectedView, setSelectedView] = useState('time');

  const currentData = useMemo(() => {
    return structures.map(s => ({
      name: s.shortName,
      fullName: s.name,
      color: s.color,
      grade: s.grade,
      union: s.datasets[selectedDataset]?.union || 0,
      find: s.datasets[selectedDataset]?.find || 0,
      height: s.datasets[selectedDataset]?.height || 0,
      memory: s.datasets[selectedDataset]?.memory || 0,
      components: s.datasets[selectedDataset]?.components || 0,
      complexity: s.complexity,
      description: s.description,
    }));
  }, [selectedDataset]);

  const bestFind = useMemo(() => {
    const finds = currentData.map(d => d.find).filter(f => f > 0);
    return Math.min(...finds);
  }, [currentData]);

  const worstFind = useMemo(() => {
    return Math.max(...currentData.map(d => d.find));
  }, [currentData]);

  return {
    selectedDataset,
    setSelectedDataset,
    selectedView,
    setSelectedView,
    currentData,
    bestFind,
    worstFind,
    datasets: datasetNames,
    structures
  };
}
