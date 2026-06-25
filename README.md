# 🚢 Global Freight Optimizer

A C++ command-line engine for modeling a global freight network and computing optimal shipping routes between hubs — seaports, airports, rail terminals, and inland warehouses — using graph algorithms.

Given a network of hubs and the routes connecting them (with associated cost and transit time), the optimizer can answer three core logistics questions:

- **Which path uses the fewest transfers?**
- **Which path is cheapest?**
- **Which path is fastest?**

---

## 📋 Table of Contents

- [Features](#-features)
- [How It Works](#-how-it-works)
- [Project Structure](#-project-structure)
- [Data Format](#-data-format)
- [Getting Started](#-getting-started)
- [Usage](#-usage)
- [Example Session](#-example-session)
- [Algorithm Details](#-algorithm-details)
- [Possible Improvements](#-possible-improvements)
- [License](#-license)

---

## ✨ Features

- 🌍 **Global Hub Network** — Models seaports, airports, inland rail, warehouses, and logistics centers as graph nodes
- 🔀 **Three Routing Strategies**
  - **Fewest Transfers** — shortest path by number of hops (BFS)
  - **Cheapest Cost** — lowest total cost in dollars (Dijkstra)
  - **Fastest Time** — lowest total transit time in hours (Dijkstra)
- 🧾 **CSV-Driven Data** — Hubs and routes are loaded from simple, editable CSV files, no recompilation needed to change the network
- 🖥️ **Interactive CLI** — Menu-driven terminal interface for exploring the network and running route queries
- 🛣️ **Path Reconstruction** — Displays the full hub-by-hub path, not just the total cost/time

## ⚙️ How It Works

The network is represented internally as a weighted directed graph:

- **Nodes** = freight hubs (`Hub` struct: ID, name, type)
- **Edges** = routes between hubs (`Edge` struct: destination, cost, time in hours)

On startup, the program reads `hubs.csv` and `routes.csv` into an adjacency list (`unordered_map<string, vector<Edge>>`), then exposes three search strategies over that graph through `FreightOptimizer`.

## 📁 Project Structure

```
freight-optimizer/
├── main.cpp              # All core logic: graph engine, algorithms, CLI, CSV parsing
├── hubs.csv              # Hub definitions (id, name, type)
├── routes.csv            # Route definitions (source, destination, cost, time)
└── freight_optimizer.exe # Prebuilt Windows binary (optional — see Getting Started)
```

## 📊 Data Format

### `hubs.csv`

Each row defines one hub: `id,name,type`

```csv
H001,Port_Shanghai,Seaport
H006,Air_Frankfurt,Airport
H010,Hub_Chicago,Inland_Rail
H011,Hub_Dallas,Inland_Warehouse
```

| Field | Description |
|---|---|
| `id` | Unique hub identifier (e.g. `H001`) |
| `name` | Human-readable hub name |
| `type` | Hub category — `Seaport`, `Airport`, `Inland_Rail`, `Inland_Warehouse`, `Inland_Logistics`, etc. |

### `routes.csv`

Each row defines one **directed** route: `source_id,destination_id,cost,time_hours`

```csv
H001,H002,350.00,48.0
H001,H025,120.00,8.0
H003,H017,140.00,6.0
```

| Field | Description |
|---|---|
| `source_id` | Origin hub ID |
| `destination_id` | Destination hub ID |
| `cost` | Cost of shipping along this route (USD) |
| `time_hours` | Transit time for this route (hours) |

> ⚠️ Routes are **one-directional**. If goods can travel both ways between two hubs, add a row for each direction.

Both files must be present in the **working directory** the program is run from, since they are loaded via relative paths (`hubs.csv`, `routes.csv`).

## 🚀 Getting Started

### Prerequisites

- A C++ compiler supporting C++11 or later (e.g. `g++`, `clang++`, MSVC)

### Build from Source

```bash
g++ -std=c++11 -O2 -o freight_optimizer main.cpp
```

### Run

Make sure `hubs.csv` and `routes.csv` are in the same directory as the executable, then run:

```bash
./freight_optimizer
```

On Windows, a prebuilt binary is included — simply run:

```bash
freight_optimizer.exe
```

## 🧑‍💻 Usage

On launch, the program loads the network and presents an interactive menu:

```
=====================================
GLOBAL FREIGHT OPTIMIZER TERMINAL
=====================================
1. Display Hub Network
2. Find Route (Fewest Transfers)
3. Find Route (Cheapest Cost)
4. Find Route (Fastest Time)
5. Exit
Select operation:
```

| Option | Action |
|---|---|
| `1` | Lists every hub in the network with its ID, name, and type |
| `2` | Finds the path with the fewest hub-to-hub transfers (BFS) |
| `3` | Finds the lowest-cost path between two hubs (Dijkstra) |
| `4` | Finds the fastest path between two hubs by transit time (Dijkstra) |
| `5` | Exits the program |

For options `2`–`4`, you'll be prompted for a **Source Hub ID** and **Destination Hub ID** (e.g. `H001`, `H011`).

## 📺 Example Session

```
Select operation: 3
Enter Source Hub ID (e.g., H001): H001
Enter Destination Hub ID: H011

Optimization: CHEAPEST COST (Dijkstra)

[ ROUTE CALCULATION ]
Port_Shanghai (H001)  -->  Port_LosAngeles (H004)  -->  Hub_Chicago (H010)  -->  Hub_Dallas (H011)
Total Cost: $3450.00
```

## 🧮 Algorithm Details

| Goal | Algorithm | Complexity | Notes |
|---|---|---|---|
| Fewest Transfers | Breadth-First Search (BFS) | `O(V + E)` | Treats every edge as equal weight (1 hop) |
| Cheapest Cost | Dijkstra's Algorithm | `O((V + E) log V)` | Uses a min-priority queue over `cost` |
| Fastest Time | Dijkstra's Algorithm | `O((V + E) log V)` | Same as above, weighted by `time_hours` instead |

Both Dijkstra variants share the same implementation (`findOptimalRoute`), parameterized by a `bool optimizeTime` flag that selects which edge weight to minimize. Paths are reconstructed by walking a `parent` map back from the destination to the source.

## 🔮 Possible Improvements

- ⚠️ Add validation/error handling for malformed CSV rows or missing files
- 🧪 Add unit tests for the BFS/Dijkstra logic in isolation
- 🔁 Support bidirectional routes via a config flag instead of duplicate rows
- 📍 Add a multi-criteria mode (e.g. weighted blend of cost + time)
- 📤 Export route results to JSON/CSV for integration with other tools
- 🖧 Wrap the engine in a small API layer for use beyond the CLI



<p align="center">Built for modeling and optimizing global freight logistics 🌐</p>
