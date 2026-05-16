import axios from 'axios';

const api = axios.create({
  baseURL: import.meta.env.VITE_API_BASE_URL || 'http://localhost:8220/api',
  timeout: 5000,
});

export const getBuildings = () => api.get('/buildings');
export const getPaths = () => api.get('/paths');
export const calculateShortestPath = (src, dest) => api.post('/calculate', { type: 'shortest_path', src, dest });
export const calculateAllPaths = (src, dest) => api.post('/calculate', { type: 'all_paths', src, dest });
export const calculateMST = () => api.post('/calculate', { type: 'mst' });
