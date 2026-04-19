import { BrowserRouter as Router, Routes, Route } from 'react-router-dom';
import Navbar from './components/Navbar';
import Home from './pages/Home';
import Analytics from './pages/Analytics';
import NetworkGraph from './pages/NetworkGraph';
import ResearchSummary from './pages/ResearchSummary';

export default function App() {
  return (
    <Router>
      <div className="min-h-screen">
        <Navbar />
        <main>
          <Routes>
            <Route path="/" element={<Home />} />
            <Route path="/analytics" element={<Analytics />} />
            <Route path="/network" element={<NetworkGraph />} />
            <Route path="/research" element={<ResearchSummary />} />
          </Routes>
        </main>
      </div>
    </Router>
  );
}
