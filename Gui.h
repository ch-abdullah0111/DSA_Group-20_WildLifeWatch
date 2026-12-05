#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <shellapi.h>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include "Person1.h"
#include "Person2.h"

#ifdef _MSC_VER
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "shell32.lib")
#endif

namespace WildLifeGui
{
    inline std::string jsonEscape(const std::string& s)
    {
        std::string out;
        out.reserve(s.size() + 16);
        for (size_t i = 0; i < s.size(); ++i)
        {
            unsigned char c = static_cast<unsigned char>(s[i]);
            switch (c)
            {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c >= 0x20) out += static_cast<char>(c);
                break;
            }
        }
        return out;
    }

    inline std::string urlDecode(const std::string& s)
    {
        std::string out;
        out.reserve(s.size());
        for (size_t i = 0; i < s.size(); ++i)
        {
            if (s[i] == '%' && i + 2 < s.size())
            {
                char hex[3] = { s[i + 1], s[i + 2], '\0' };
                char ch = static_cast<char>(std::strtol(hex, nullptr, 16));
                out += ch;
                i += 2;
            }
            else if (s[i] == '+')
            {
                out += ' ';
            }
            else
            {
                out += s[i];
            }
        }
        return out;
    }

    inline std::string getQueryParam(const std::string& query, const std::string& key)
    {
        std::string token = key + "=";
        size_t pos = 0;
        while (pos < query.size())
        {
            size_t amp = query.find('&', pos);
            std::string pair = (amp == std::string::npos) ? query.substr(pos) : query.substr(pos, amp - pos);
            if (pair.rfind(token, 0) == 0)
                return urlDecode(pair.substr(token.size()));
            if (amp == std::string::npos) break;
            pos = amp + 1;
        }
        return "";
    }

    template <typename Fn>
    inline std::string captureCout(Fn fn)
    {
        std::ostringstream oss;
        std::streambuf* oldBuf = std::cout.rdbuf(oss.rdbuf());
        fn();
        std::cout.rdbuf(oldBuf);
        return oss.str();
    }

    inline std::string buildGraphJson(Graph& g, int nextId)
    {
        std::ostringstream js;
        js << "{\"nextId\":" << nextId << ",\"nodes\":[";
        int n = g.getCount();
        for (int i = 0; i < n; ++i)
        {
            if (i > 0) js << ",";
            js << "{\"id\":" << i << ",\"name\":\"" << jsonEscape(g.getName(i)) << "\"}";
        }
        js << "],\"edges\":[";
        bool firstEdge = true;
        for (int i = 0; i < n; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                if (g.connected(i, j))
                {
                    if (!firstEdge) js << ",";
                    js << "[" << i << "," << j << "]";
                    firstEdge = false;
                }
            }
        }
        js << "]}";
        return js.str();
    }

    inline std::vector<int> computeTraversalOrder(Graph& g, int start, bool isBfs)
    {
        std::vector<int> order;
        bool seen[10] = { false };
        if (isBfs)
        {
            Queue q;
            q.enqueue(start);
            seen[start] = true;
            while (!q.isEmpty())
            {
                int u = q.dequeue();
                order.push_back(u);
                for (int v = 0; v < g.getCount(); ++v)
                {
                    if (g.connected(u, v) && !seen[v])
                    {
                        seen[v] = true;
                        q.enqueue(v);
                    }
                }
            }
        }
        else
        {
            int stack[10];
            int top = 0;
            stack[top++] = start;
            while (top > 0)
            {
                int u = stack[--top];
                if (seen[u]) continue;
                seen[u] = true;
                order.push_back(u);
                for (int v = g.getCount() - 1; v >= 0; --v)
                {
                    if (g.connected(u, v) && !seen[v])
                        stack[top++] = v;
                }
            }
        }
        return order;
    }

    inline const char* getHtmlPage()
    {
        return R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8" />
<meta name="viewport" content="width=device-width, initial-scale=1.0" />
<title>WildLifeWatch // Ranger Command Center</title>
<style>
  :root {
    --bg: #070e0a;
    --panel: rgba(14, 27, 20, 0.84);
    --panel-solid: #0e1b14;
    --border: rgba(52, 211, 153, 0.18);
    --border-strong: rgba(52, 211, 153, 0.38);
    --text: #ecfdf5;
    --muted: #86a395;
    --emerald: #10b981;
    --emerald-bright: #34d399;
    --amber: #f59e0b;
    --amber-bright: #fbbf24;
    --crimson: #ef4444;
    --cyan: #06b6d4;
    --blue: #3b82f6;
  }
  * { box-sizing: border-box; margin: 0; padding: 0; }
  html, body {
    height: 100%;
    font-family: "Segoe UI", system-ui, -apple-system, sans-serif;
    background:
      radial-gradient(circle at 15% 15%, rgba(16, 185, 129, 0.16), transparent 40%),
      radial-gradient(circle at 85% 20%, rgba(6, 182, 212, 0.12), transparent 38%),
      radial-gradient(circle at 60% 90%, rgba(245, 158, 11, 0.10), transparent 45%),
      var(--bg);
    color: var(--text);
    overflow: hidden;
  }
  .app {
    display: grid;
    grid-template-columns: 260px 1fr;
    grid-template-rows: 64px 1fr 34px;
    grid-template-areas:
      "header header"
      "sidebar main"
      "footer footer";
    height: 100vh;
    gap: 14px;
    padding: 14px;
  }
  .header {
    grid-area: header;
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 0 22px;
    background: linear-gradient(135deg, rgba(16, 42, 29, 0.92), rgba(10, 22, 16, 0.92));
    border: 1px solid var(--border-strong);
    border-radius: 16px;
    box-shadow: 0 12px 32px rgba(0, 0, 0, 0.45), inset 0 1px 0 rgba(255,255,255,0.06);
  }
  .brand {
    display: flex;
    align-items: center;
    gap: 14px;
  }
  .brand-badge {
    width: 38px;
    height: 38px;
    border-radius: 11px;
    background: linear-gradient(135deg, #10b981, #059669);
    display: grid;
    place-items: center;
    font-weight: 800;
    font-size: 16px;
    color: #032216;
    box-shadow: 0 0 20px rgba(16, 185, 129, 0.45);
  }
  .brand-title {
    font-size: 18px;
    font-weight: 700;
    letter-spacing: 0.6px;
  }
  .brand-sub {
    font-size: 12px;
    color: var(--muted);
    letter-spacing: 0.4px;
  }
  .header-pills {
    display: flex;
    align-items: center;
    gap: 10px;
  }
  .pill {
    display: inline-flex;
    align-items: center;
    gap: 7px;
    padding: 6px 12px;
    border-radius: 999px;
    background: rgba(16, 185, 129, 0.12);
    border: 1px solid rgba(52, 211, 153, 0.28);
    font-size: 12px;
    font-weight: 600;
    color: var(--emerald-bright);
    white-space: nowrap;
  }
  .dot {
    width: 8px;
    height: 8px;
    border-radius: 50%;
    background: var(--emerald-bright);
    box-shadow: 0 0 10px var(--emerald-bright);
  }
  .sidebar {
    grid-area: sidebar;
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 16px;
    padding: 16px;
    display: flex;
    flex-direction: column;
    gap: 10px;
    backdrop-filter: blur(16px);
    box-shadow: 0 14px 36px rgba(0, 0, 0, 0.4);
    overflow-y: auto;
  }
  .sidebar-label {
    font-size: 11px;
    font-weight: 700;
    text-transform: uppercase;
    letter-spacing: 1.2px;
    color: var(--muted);
    margin: 4px 0 2px 4px;
  }
  .nav-btn {
    display: flex;
    align-items: center;
    gap: 12px;
    width: 100%;
    padding: 12px 14px;
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 12px;
    background: rgba(255, 255, 255, 0.04);
    color: var(--text);
    font-size: 14px;
    font-weight: 600;
    cursor: pointer;
    text-align: left;
    transition: transform 0.15s ease, background 0.18s ease, border-color 0.18s ease, box-shadow 0.18s ease;
  }
  .nav-btn:hover {
    transform: translateY(-1px);
    background: rgba(255, 255, 255, 0.09);
    border-color: rgba(255, 255, 255, 0.22);
  }
  .nav-btn:active { transform: translateY(0); }
  .nav-btn .ico {
    width: 28px;
    height: 28px;
    border-radius: 8px;
    display: grid;
    place-items: center;
    font-size: 14px;
    font-weight: 800;
    flex-shrink: 0;
  }
  .btn-add {
    background: linear-gradient(135deg, rgba(16, 185, 129, 0.28), rgba(5, 150, 105, 0.20));
    border-color: rgba(52, 211, 153, 0.4);
  }
  .btn-add .ico { background: #10b981; color: #032216; }
  .btn-sightings .ico { background: rgba(6, 182, 212, 0.25); color: #22d3ee; }
  .btn-search .ico { background: rgba(59, 130, 246, 0.25); color: #60a5fa; }
  .btn-tracker .ico { background: rgba(132, 204, 22, 0.25); color: #a3e635; }
  .btn-bfs .ico { background: rgba(245, 158, 11, 0.25); color: #fbbf24; }
  .btn-dfs .ico { background: rgba(249, 115, 22, 0.25); color: #fb923c; }
  .btn-alert {
    background: linear-gradient(135deg, rgba(239, 68, 68, 0.22), rgba(185, 28, 28, 0.14));
    border-color: rgba(248, 113, 113, 0.35);
  }
  .btn-alert .ico { background: #ef4444; color: #fff; }
  .btn-exit {
    margin-top: auto;
    background: rgba(100, 116, 139, 0.14);
    border-color: rgba(148, 163, 184, 0.2);
  }
  .btn-exit .ico { background: rgba(148, 163, 184, 0.22); color: #cbd5e1; }

  .main {
    grid-area: main;
    display: grid;
    grid-template-rows: minmax(250px, 1.35fr) auto minmax(150px, 0.75fr);
    gap: 14px;
    min-height: 0;
  }
  .card {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 16px;
    backdrop-filter: blur(16px);
    box-shadow: 0 14px 36px rgba(0, 0, 0, 0.4);
    overflow: hidden;
    display: flex;
    flex-direction: column;
    min-height: 0;
  }
  .card-head {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 12px 18px;
    border-bottom: 1px solid rgba(255, 255, 255, 0.06);
    gap: 12px;
    flex-wrap: wrap;
  }
  .card-title {
    font-size: 13px;
    font-weight: 700;
    letter-spacing: 0.7px;
    text-transform: uppercase;
    color: var(--emerald-bright);
  }
  .legend {
    display: flex;
    align-items: center;
    gap: 14px;
    font-size: 12px;
    color: var(--muted);
  }
  .legend-item { display: inline-flex; align-items: center; gap: 6px; }
  .swatch { width: 10px; height: 10px; border-radius: 50%; display: inline-block; }

  .map-wrap {
    position: relative;
    flex: 1;
    min-height: 0;
    background: radial-gradient(circle at center, rgba(16, 185, 129, 0.07), transparent 70%);
  }
  canvas#parkMap {
    width: 100%;
    height: 100%;
    display: block;
    cursor: pointer;
  }

  .controls-bar {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 16px;
    padding: 14px 18px;
    display: grid;
    grid-template-columns: repeat(4, minmax(140px, 1fr));
    gap: 14px;
    align-items: end;
    backdrop-filter: blur(16px);
  }
  .field {
    display: flex;
    flex-direction: column;
    gap: 6px;
    min-width: 0;
  }
  .field label {
    font-size: 11px;
    font-weight: 700;
    text-transform: uppercase;
    letter-spacing: 0.8px;
    color: var(--muted);
  }
  .field input, .field select {
    width: 100%;
    height: 38px;
    padding: 0 12px;
    border-radius: 10px;
    border: 1px solid rgba(52, 211, 153, 0.24);
    background: rgba(7, 14, 10, 0.85);
    color: var(--text);
    font-size: 14px;
    outline: none;
    transition: border-color 0.15s ease, box-shadow 0.15s ease;
  }
  .field input:focus, .field select:focus {
    border-color: var(--emerald-bright);
    box-shadow: 0 0 0 3px rgba(16, 185, 129, 0.18);
  }

  .console-body {
    flex: 1;
    padding: 14px 18px;
    overflow-y: auto;
    font-family: "Cascadia Code", "Consolas", monospace;
    font-size: 13px;
    line-height: 1.55;
    display: flex;
    flex-direction: column;
    gap: 10px;
  }
  .log-entry {
    padding: 10px 14px;
    border-radius: 10px;
    background: rgba(255, 255, 255, 0.035);
    border-left: 3px solid var(--emerald);
    white-space: pre-wrap;
    word-break: break-word;
  }
  .log-entry.warn { border-left-color: var(--amber); background: rgba(245, 158, 11, 0.08); }
  .log-entry.alert { border-left-color: var(--crimson); background: rgba(239, 68, 68, 0.10); }
  .log-title {
    font-family: "Segoe UI", sans-serif;
    font-size: 11px;
    font-weight: 700;
    letter-spacing: 0.8px;
    text-transform: uppercase;
    color: var(--emerald-bright);
    margin-bottom: 4px;
  }
  .log-entry.warn .log-title { color: var(--amber-bright); }
  .log-entry.alert .log-title { color: #f87171; }

  .clear-btn {
    padding: 4px 10px;
    border-radius: 8px;
    border: 1px solid rgba(255,255,255,0.14);
    background: rgba(255,255,255,0.05);
    color: var(--muted);
    font-size: 12px;
    cursor: pointer;
  }
  .clear-btn:hover { color: var(--text); border-color: rgba(255,255,255,0.28); }

  .footer {
    grid-area: footer;
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 0 16px;
    font-size: 12px;
    color: var(--muted);
    background: rgba(12, 22, 17, 0.75);
    border: 1px solid var(--border);
    border-radius: 10px;
  }
</style>
</head>
<body>
  <div class="app">
    <header class="header">
      <div class="brand">
        <div class="brand-badge">WW</div>
        <div>
          <div class="brand-title">WildLifeWatch // Ranger Command Center</div>
          <div class="brand-sub">DSA Park Monitoring &amp; Alert System</div>
        </div>
      </div>
      <div class="header-pills">
        <div class="pill"><span class="dot"></span><span id="zoneCountPill">5 Zones Active</span></div>
        <div class="pill" id="nextIdPill">Next Sighting ID: #1</div>
      </div>
    </header>

    <aside class="sidebar">
      <div class="sidebar-label">Sightings &amp; Tracking</div>
      <button class="nav-btn btn-add" onclick="doAddSighting()">
        <span class="ico">+</span><span>Add Sighting</span>
      </button>
      <button class="nav-btn btn-sightings" onclick="doShowAll()">
        <span class="ico">&#9776;</span><span>Show All Sightings</span>
      </button>
      <button class="nav-btn btn-search" onclick="doSearch()">
        <span class="ico">&#128269;</span><span>Search Sighting ID</span>
      </button>
      <button class="nav-btn btn-tracker" onclick="doTracker()">
        <span class="ico">#</span><span>Animal Tracker</span>
      </button>

      <div class="sidebar-label">Graph &amp; Alerts</div>
      <button class="nav-btn btn-bfs" onclick="doTraverse('bfs')">
        <span class="ico">B</span><span>BFS from Location</span>
      </button>
      <button class="nav-btn btn-dfs" onclick="doTraverse('dfs')">
        <span class="ico">D</span><span>DFS from Location</span>
      </button>
      <button class="nav-btn btn-alert" onclick="doPopAlert()">
        <span class="ico">!</span><span>Show Top Alert</span>
      </button>

      <button class="nav-btn btn-exit" onclick="doExit()">
        <span class="ico">&#10005;</span><span>Exit Application</span>
      </button>
    </aside>

    <main class="main">
      <section class="card">
        <div class="card-head">
          <div class="card-title">3D-Depth Interactive Park Map (Click a Zone Node)</div>
          <div class="legend">
            <span class="legend-item"><span class="swatch" style="background:#10b981"></span>Selected</span>
            <span class="legend-item"><span class="swatch" style="background:#f59e0b"></span>Visited (BFS/DFS)</span>
            <span class="legend-item"><span class="swatch" style="background:#1e3a2f; border:1px solid #34d399"></span>Zone</span>
          </div>
        </div>
        <div class="map-wrap">
          <canvas id="parkMap"></canvas>
        </div>
      </section>

      <section class="controls-bar">
        <div class="field">
          <label for="animalInput">Animal Name (1 Word)</label>
          <input id="animalInput" type="text" placeholder="e.g. Tiger" />
        </div>
        <div class="field">
          <label for="zoneSelect">Park Zone</label>
          <select id="zoneSelect" onchange="onZoneChange()"></select>
        </div>
        <div class="field">
          <label for="countInput">Animal Count</label>
          <input id="countInput" type="number" min="1" value="1" />
        </div>
        <div class="field">
          <label for="searchIdInput">Search Sighting ID</label>
          <input id="searchIdInput" type="number" min="1" value="1" />
        </div>
      </section>

      <section class="card">
        <div class="card-head">
          <div class="card-title">Live Telemetry &amp; Output Console</div>
          <button class="clear-btn" onclick="clearLog()">Clear Log</button>
        </div>
        <div class="console-body" id="consoleBody"></div>
      </section>
    </main>

    <footer class="footer">
      <span id="statusText">Status: Ready</span>
      <span>Graph &bull; BST &bull; HashTable &bull; Max-Heap</span>
    </footer>
  </div>

<script>
  let graphData = { nextId: 1, nodes: [], edges: [] };
  let selectedZone = 0;
  let visitedOrder = [];
  let nodePositions = [];

  const canvas = document.getElementById('parkMap');
  const ctx = canvas.getContext('2d');

  function setStatus(msg) {
    document.getElementById('statusText').textContent = 'Status: ' + msg;
  }

  function addLog(title, text, kind = 'normal') {
    const body = document.getElementById('consoleBody');
    const div = document.createElement('div');
    div.className = 'log-entry' + (kind === 'warn' ? ' warn' : kind === 'alert' ? ' alert' : '');
    const t = document.createElement('div');
    t.className = 'log-title';
    t.textContent = title;
    const p = document.createElement('div');
    p.textContent = (text && text.trim()) ? text.trim() : '(no output)';
    div.appendChild(t);
    div.appendChild(p);
    body.prepend(div);
  }

  function clearLog() {
    document.getElementById('consoleBody').innerHTML = '';
  }

  function getNodeRadius(w, h) {
    return Math.max(16, Math.min(24, Math.floor(Math.min(w, h) * 0.085)));
  }

  function computePositions(w, h) {
    const n = graphData.nodes.length;
    const R = getNodeRadius(w, h);
    const topPad = R + 18;
    const bottomPad = R + 34;
    const sidePad = Math.max(70, R + 48);
    const usableH = Math.max(60, h - topPad - bottomPad);
    const cx = w / 2;
    nodePositions = [];
    if (n === 5) {
      const dx = Math.min(220, Math.max(80, (w - sidePad * 2) * 0.38));
      nodePositions = [
        { x: cx,      y: topPad },
        { x: cx - dx, y: topPad + usableH * 0.48 },
        { x: cx + dx, y: topPad + usableH * 0.48 },
        { x: cx - dx, y: h - bottomPad },
        { x: cx + dx, y: h - bottomPad }
      ];
      return;
    }
    const rx = Math.max(60, (w - sidePad * 2) / 2);
    const ry = Math.max(40, usableH / 2);
    const cy = topPad + usableH / 2;
    for (let i = 0; i < n; i++) {
      const angle = -Math.PI / 2 + (i * 2 * Math.PI) / Math.max(1, n);
      nodePositions.push({
        x: cx + Math.cos(angle) * rx,
        y: cy + Math.sin(angle) * ry
      });
    }
  }

  function drawMap() {
    const rect = canvas.parentElement.getBoundingClientRect();
    const dpr = window.devicePixelRatio || 1;
    canvas.width = Math.max(1, Math.floor(rect.width * dpr));
    canvas.height = Math.max(1, Math.floor(rect.height * dpr));
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);

    const w = rect.width;
    const h = rect.height;
    ctx.clearRect(0, 0, w, h);

    // Subtle coordinate grid
    ctx.strokeStyle = 'rgba(52, 211, 153, 0.05)';
    ctx.lineWidth = 1;
    for (let x = 24; x < w; x += 36) {
      ctx.beginPath(); ctx.moveTo(x, 0); ctx.lineTo(x, h); ctx.stroke();
    }
    for (let y = 24; y < h; y += 36) {
      ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(w, y); ctx.stroke();
    }

    if (!graphData.nodes.length) return;
    computePositions(w, h);

    // Draw edges with 3D glow
    for (const [a, b] of graphData.edges) {
      const pa = nodePositions[a];
      const pb = nodePositions[b];
      const active = visitedOrder.includes(a) && visitedOrder.includes(b);

      ctx.save();
      ctx.beginPath();
      ctx.moveTo(pa.x, pa.y);
      ctx.lineTo(pb.x, pb.y);
      ctx.lineWidth = active ? 5 : 3;
      ctx.strokeStyle = active ? 'rgba(245, 158, 11, 0.85)' : 'rgba(52, 211, 153, 0.28)';
      ctx.shadowColor = active ? 'rgba(245, 158, 11, 0.6)' : 'rgba(16, 185, 129, 0.25)';
      ctx.shadowBlur = active ? 14 : 6;
      ctx.stroke();
      ctx.restore();
    }

    // Draw 3D-shaded sphere nodes
    const R = getNodeRadius(w, h);
    for (let i = 0; i < graphData.nodes.length; i++) {
      const node = graphData.nodes[i];
      const p = nodePositions[i];
      const isSel = i === selectedZone;
      const visitIdx = visitedOrder.indexOf(i);
      const isVis = visitIdx !== -1;

      ctx.save();
      // Outer aura ring for selected/visited
      if (isSel || isVis) {
        ctx.beginPath();
        ctx.arc(p.x, p.y, R + 7, 0, Math.PI * 2);
        ctx.strokeStyle = isSel ? 'rgba(52, 211, 153, 0.7)' : 'rgba(251, 191, 36, 0.7)';
        ctx.lineWidth = 2.5;
        ctx.stroke();
      }

      // Drop shadow
      ctx.shadowColor = 'rgba(0, 0, 0, 0.65)';
      ctx.shadowBlur = 14;
      ctx.shadowOffsetY = 6;

      // 3D Sphere radial gradient
      const grad = ctx.createRadialGradient(p.x - 8, p.y - 8, 4, p.x, p.y, R);
      if (isSel) {
        grad.addColorStop(0, '#6ee7b7');
        grad.addColorStop(0.45, '#10b981');
        grad.addColorStop(1, '#064e3b');
      } else if (isVis) {
        grad.addColorStop(0, '#fde68a');
        grad.addColorStop(0.45, '#f59e0b');
        grad.addColorStop(1, '#78350f');
      } else {
        grad.addColorStop(0, '#345c49');
        grad.addColorStop(0.55, '#173326');
        grad.addColorStop(1, '#091711');
      }

      ctx.beginPath();
      ctx.arc(p.x, p.y, R, 0, Math.PI * 2);
      ctx.fillStyle = grad;
      ctx.fill();
      ctx.restore();

      // Crisp rim
      ctx.beginPath();
      ctx.arc(p.x, p.y, R, 0, Math.PI * 2);
      ctx.strokeStyle = isSel ? '#a7f3d0' : isVis ? '#fde68a' : 'rgba(52, 211, 153, 0.45)';
      ctx.lineWidth = 1.6;
      ctx.stroke();

      // Zone index
      ctx.fillStyle = '#ffffff';
      ctx.font = '700 14px "Segoe UI", sans-serif';
      ctx.textAlign = 'center';
      ctx.textBaseline = 'middle';
      ctx.fillText(String(node.id), p.x, p.y);

      // Step badge if visited
      if (isVis) {
        ctx.fillStyle = '#fbbf24';
        ctx.beginPath();
        ctx.arc(p.x + R - 2, p.y - R + 2, 10, 0, Math.PI * 2);
        ctx.fill();
        ctx.fillStyle = '#1f1202';
        ctx.font = '800 10px "Segoe UI", sans-serif';
        ctx.fillText(String(visitIdx + 1), p.x + R - 2, p.y - R + 2);
      }

      // Label pill below node (never overlaps)
      ctx.font = '600 12px "Segoe UI", sans-serif';
      const labelW = ctx.measureText(node.name).width + 16;
      const ly = p.y + R + 16;
      ctx.fillStyle = 'rgba(7, 14, 10, 0.82)';
      ctx.beginPath();
      ctx.roundRect(p.x - labelW / 2, ly - 10, labelW, 20, 6);
      ctx.fill();
      ctx.fillStyle = isSel ? '#6ee7b7' : '#e2f5ec';
      ctx.fillText(node.name, p.x, ly);
    }
  }

  canvas.addEventListener('click', (e) => {
    const rect = canvas.getBoundingClientRect();
    const mx = e.clientX - rect.left;
    const my = e.clientY - rect.top;
    for (let i = 0; i < nodePositions.length; i++) {
      const dx = mx - nodePositions[i].x;
      const dy = my - nodePositions[i].y;
      if (dx * dx + dy * dy <= 28 * 28) {
        selectedZone = i;
        document.getElementById('zoneSelect').value = String(i);
        setStatus('Selected zone ' + graphData.nodes[i].name);
        drawMap();
        break;
      }
    }
  });

  window.addEventListener('resize', drawMap);

  function onZoneChange() {
    selectedZone = parseInt(document.getElementById('zoneSelect').value, 10) || 0;
    drawMap();
  }

  async function refreshState() {
    const res = await fetch('/api/state');
    graphData = await res.json();
    const sel = document.getElementById('zoneSelect');
    const prev = sel.value;
    sel.innerHTML = '';
    for (const n of graphData.nodes) {
      const opt = document.createElement('option');
      opt.value = String(n.id);
      opt.textContent = n.id + '. ' + n.name;
      sel.appendChild(opt);
    }
    if (prev !== '' && parseInt(prev, 10) < graphData.nodes.length) {
      sel.value = prev;
      selectedZone = parseInt(prev, 10);
    }
    document.getElementById('zoneCountPill').textContent = graphData.nodes.length + ' Zones Active';
    document.getElementById('nextIdPill').textContent = 'Next Sighting ID: #' + graphData.nextId;
    drawMap();
  }

  async function doAddSighting() {
    const animal = document.getElementById('animalInput').value.trim();
    const loc = document.getElementById('zoneSelect').value;
    const count = document.getElementById('countInput').value;
    visitedOrder = [];
    const res = await fetch(`/api/add?name=${encodeURIComponent(animal)}&loc=${encodeURIComponent(loc)}&count=${encodeURIComponent(count)}`);
    const data = await res.json();
    addLog('Add Sighting', data.output, data.alertTriggered ? 'alert' : (data.ok ? 'normal' : 'warn'));
    if (data.ok) {
      document.getElementById('animalInput').value = '';
      setStatus('Saved sighting #' + (data.nextId - 1));
    } else {
      setStatus('Input validation error');
    }
    await refreshState();
  }

  async function doShowAll() {
    visitedOrder = [];
    const res = await fetch('/api/sightings');
    const data = await res.json();
    addLog('All Sightings (BST Inorder)', data.output);
    setStatus('Displayed all sightings');
    drawMap();
  }

  async function doSearch() {
    visitedOrder = [];
    const id = document.getElementById('searchIdInput').value;
    const res = await fetch(`/api/search?id=${encodeURIComponent(id)}`);
    const data = await res.json();
    addLog('Search Sighting ID #' + id, data.output);
    setStatus('Searched sighting #' + id);
    drawMap();
  }

  async function doTracker() {
    visitedOrder = [];
    const res = await fetch('/api/tracker');
    const data = await res.json();
    addLog('Animal Tracker (HashTable)', data.output);
    setStatus('Displayed animal tracker');
    drawMap();
  }

  async function doTraverse(kind) {
    const start = document.getElementById('zoneSelect').value;
    const res = await fetch(`/api/${kind}?start=${encodeURIComponent(start)}`);
    const data = await res.json();
    visitedOrder = data.order || [];
    addLog(kind.toUpperCase() + ' Traversal from Zone ' + start, data.output, 'warn');
    setStatus(kind.toUpperCase() + ' completed from ' + (graphData.nodes[start]?.name || start));
    drawMap();
  }

  async function doPopAlert() {
    visitedOrder = [];
    const res = await fetch('/api/alert');
    const data = await res.json();
    const isReal = data.output && !data.output.includes('No alerts');
    addLog('Top Priority Alert (Max-Heap)', data.output, isReal ? 'alert' : 'normal');
    setStatus('Popped top alert');
    drawMap();
  }

  async function doExit() {
    await fetch('/api/exit').catch(() => {});
    addLog('Session Ended', 'Application closed. You may close this window.');
    setStatus('Exited');
    window.close();
  }

  refreshState().then(() => {
    addLog('WildLifeWatch Ready', 'Connected to C++ Graph, BST, HashTable, and Max-Heap backend.');
  });
</script>
</body>
</html>)HTML";
    }

    inline void sendHttp(SOCKET client, const std::string& status, const std::string& contentType, const std::string& body)
    {
        std::ostringstream resp;
        resp << "HTTP/1.1 " << status << "\r\n"
             << "Content-Type: " << contentType << "\r\n"
             << "Content-Length: " << body.size() << "\r\n"
             << "Cache-Control: no-store\r\n"
             << "Connection: close\r\n\r\n"
             << body;
        std::string full = resp.str();
        send(client, full.c_str(), static_cast<int>(full.size()), 0);
    }

    inline void launchAppWindow(const std::string& url)
    {
        std::string edgeArgs = "--app=" + url + " --window-size=1280,860";
        HINSTANCE r = ShellExecuteA(nullptr, "open", "msedge.exe", edgeArgs.c_str(), nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(r) <= 32)
            ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

inline int runGui(Graph& g, BST& tree, HashTable& animals, Heap& alerts, int& nextId)
{
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
        return 1;

    SOCKET srv = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (srv == INVALID_SOCKET)
    {
        WSACleanup();
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0; // Ephemeral free port

    if (bind(srv, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR ||
        listen(srv, 16) == SOCKET_ERROR)
    {
        closesocket(srv);
        WSACleanup();
        return 1;
    }

    int addrLen = sizeof(addr);
    getsockname(srv, reinterpret_cast<sockaddr*>(&addr), &addrLen);
    unsigned short port = ntohs(addr.sin_port);

    std::string url = "http://127.0.0.1:" + std::to_string(port) + "/";
    std::cout << "WildLifeWatch GUI running at " << url << std::endl;
    WildLifeGui::launchAppWindow(url);

    bool running = true;
    while (running)
    {
        SOCKET client = accept(srv, nullptr, nullptr);
        if (client == INVALID_SOCKET) break;

        char buf[4096];
        int received = recv(client, buf, sizeof(buf) - 1, 0);
        if (received <= 0)
        {
            closesocket(client);
            continue;
        }
        buf[received] = '\0';
        std::string req(buf, received);

        // Parse request line: "GET /path?query HTTP/1.1"
        size_t sp1 = req.find(' ');
        size_t sp2 = (sp1 != std::string::npos) ? req.find(' ', sp1 + 1) : std::string::npos;
        std::string target = (sp1 != std::string::npos && sp2 != std::string::npos)
            ? req.substr(sp1 + 1, sp2 - sp1 - 1) : "/";

        size_t qPos = target.find('?');
        std::string path = (qPos == std::string::npos) ? target : target.substr(0, qPos);
        std::string query = (qPos == std::string::npos) ? "" : target.substr(qPos + 1);

        if (path == "/")
        {
            WildLifeGui::sendHttp(client, "200 OK", "text/html; charset=utf-8", WildLifeGui::getHtmlPage());
        }
        else if (path == "/api/state")
        {
            WildLifeGui::sendHttp(client, "200 OK", "application/json", WildLifeGui::buildGraphJson(g, nextId));
        }
        else if (path == "/api/add")
        {
            std::string rawName = WildLifeGui::getQueryParam(query, "name");
            int loc = std::atoi(WildLifeGui::getQueryParam(query, "loc").c_str());
            int count = std::atoi(WildLifeGui::getQueryParam(query, "count").c_str());

            size_t f = rawName.find_first_not_of(" \t\r\n");
            std::string cleanName;
            if (f != std::string::npos)
            {
                size_t l = rawName.find_first_of(" \t\r\n", f);
                cleanName = (l == std::string::npos) ? rawName.substr(f) : rawName.substr(f, l - f);
                if (cleanName.size() >= 30) cleanName.resize(29);
            }

            bool ok = false;
            bool alertTriggered = false;
            std::ostringstream out;
            if (cleanName.empty())
            {
                out << "Please enter an animal name (one word).";
            }
            else if (loc < 0 || loc >= g.getCount())
            {
                out << "Invalid location.";
            }
            else if (count <= 0)
            {
                out << "Number of animals must be at least 1.";
            }
            else
            {
                AnimalNode* old = animals.find(cleanName.c_str());
                if (old != nullptr && old->location != loc && !g.connected(old->location, loc))
                {
                    alerts.push(9, cleanName.c_str(), g.getName(loc), 1);
                    alertTriggered = true;
                    out << "[ALERT] Unusual movement: " << cleanName << " (" << old->locName << " -> " << g.getName(loc) << ", Priority 9)\n";
                }
                if (count >= 10)
                {
                    alerts.push(count, cleanName.c_str(), g.getName(loc), 2);
                    alertTriggered = true;
                    out << "[ALERT] Large group: " << cleanName << " x" << count << " at " << g.getName(loc) << " (Priority " << count << ")\n";
                }
                animals.record(cleanName.c_str(), loc, g.getName(loc));
                tree.add(nextId, cleanName.c_str(), g.getName(loc), count);
                out << "Sighting saved with ID " << nextId;
                nextId++;
                ok = true;
            }

            std::ostringstream js;
            js << "{\"ok\":" << (ok ? "true" : "false")
               << ",\"alertTriggered\":" << (alertTriggered ? "true" : "false")
               << ",\"nextId\":" << nextId
               << ",\"output\":\"" << WildLifeGui::jsonEscape(out.str()) << "\"}";
            WildLifeGui::sendHttp(client, "200 OK", "application/json", js.str());
        }
        else if (path == "/api/sightings")
        {
            std::string out = WildLifeGui::captureCout([&]() { tree.display(); });
            WildLifeGui::sendHttp(client, "200 OK", "application/json",
                "{\"output\":\"" + WildLifeGui::jsonEscape(out) + "\"}");
        }
        else if (path == "/api/search")
        {
            int id = std::atoi(WildLifeGui::getQueryParam(query, "id").c_str());
            std::string out = WildLifeGui::captureCout([&]() { tree.search(id); });
            WildLifeGui::sendHttp(client, "200 OK", "application/json",
                "{\"output\":\"" + WildLifeGui::jsonEscape(out) + "\"}");
        }
        else if (path == "/api/tracker")
        {
            std::string out = WildLifeGui::captureCout([&]() { animals.display(); });
            if (out.empty()) out = "No animals tracked yet.";
            WildLifeGui::sendHttp(client, "200 OK", "application/json",
                "{\"output\":\"" + WildLifeGui::jsonEscape(out) + "\"}");
        }
        else if (path == "/api/bfs" || path == "/api/dfs")
        {
            int start = std::atoi(WildLifeGui::getQueryParam(query, "start").c_str());
            if (start < 0 || start >= g.getCount())
            {
                WildLifeGui::sendHttp(client, "200 OK", "application/json",
                    "{\"order\":[],\"output\":\"Invalid location\"}");
            }
            else
            {
                bool isBfs = (path == "/api/bfs");
                std::vector<int> order = WildLifeGui::computeTraversalOrder(g, start, isBfs);
                std::string out = WildLifeGui::captureCout([&]() {
                    if (isBfs) bfs(g, start);
                    else { bool seen[10] = {false}; dfs(g, start, seen); std::cout << std::endl; }
                });
                std::ostringstream js;
                js << "{\"order\":[";
                for (size_t i = 0; i < order.size(); ++i)
                {
                    if (i > 0) js << ",";
                    js << order[i];
                }
                js << "],\"output\":\"" << WildLifeGui::jsonEscape(out) << "\"}";
                WildLifeGui::sendHttp(client, "200 OK", "application/json", js.str());
            }
        }
        else if (path == "/api/alert")
        {
            std::string out = WildLifeGui::captureCout([&]() { alerts.pop(); });
            WildLifeGui::sendHttp(client, "200 OK", "application/json",
                "{\"output\":\"" + WildLifeGui::jsonEscape(out) + "\"}");
        }
        else if (path == "/api/exit")
        {
            WildLifeGui::sendHttp(client, "200 OK", "application/json", "{\"ok\":true}");
            running = false;
        }
        else
        {
            WildLifeGui::sendHttp(client, "404 Not Found", "text/plain", "Not Found");
        }

        closesocket(client);
    }

    closesocket(srv);
    WSACleanup();
    return 0;
}
