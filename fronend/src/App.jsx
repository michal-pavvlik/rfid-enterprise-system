import { Routes, Route, Link } from "react-router-dom";
import Dashboard from "./pages/Dashboard";

function Home() {
  return <h1>Strona główna</h1>;
}

export default function App() {
  return (
    <>
      <nav>
        <Link to="/">Home</Link> | <Link to="/dashboard">Dashboard</Link>
      </nav>

      <Routes>
        <Route path="/" element={<Home />} />
        <Route path="/dashboard" element={<Dashboard />} />
        <Route path="*" element={<h1>404 – No such page</h1>} />
      </Routes>
    </>
  );
}