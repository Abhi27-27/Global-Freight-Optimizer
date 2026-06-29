# Global Freight Optimizer

A command-line C++ tool that models a global freight network and finds the best route
between two hubs. The network has 50 hubs and 100 one-way routes, each with a cost and
a travel time, loaded from CSV files. You can optimize for the fewest transfers, the
cheapest cost, or the fastest time.

## What it does

The hubs and routes form a directed weighted graph. Hubs are the nodes and routes are
the edges, and every edge carries two numbers, a cost and a time. Given a start and an
end hub, the program finds the best path one of three ways:

- Fewest transfers, using breadth-first search
- Cheapest cost, using Dijkstra's algorithm on the cost
- Fastest time, using Dijkstra's algorithm on the time

The fewest-transfers option counts the number of routes and ignores the cost and time.
The cheapest and fastest options use Dijkstra, which takes the numbers on each route
into account, so a longer path with several stops can win if its total is lower.

## How it is built

The graph logic lives in a single class. The data shapes (a hub and an edge) are
defined as small structs separate from the algorithms. Hubs and their outgoing routes
are stored in hash maps, which give constant-time lookups.

- The graph is stored as an adjacency list: each hub maps to the list of routes
  leaving it.
- Dijkstra uses a priority queue so it always extends the cheapest known path next.
- The path is rebuilt at the end by following a parent record backward from the
  destination to the start.

## Files

```
main.cpp        the FreightOptimizer class, the algorithms, and the menu
hubs.csv        50 hubs as id,name,type
routes.csv      100 routes as source,destination,cost,time
```

## Build and run

You need a C++ compiler that supports C++17 (g++ or clang).

```bash
g++ -O2 -std=c++17 main.cpp -o freight
./freight
```

On Windows:

```bash
g++ -O2 -std=c++17 main.cpp -o freight.exe
freight.exe
```

Run it from the folder that contains hubs.csv and routes.csv, since it reads those
files from the current directory.

## Using it

The program shows a menu:

1. Display all hubs
2. Find the route with the fewest transfers
3. Find the cheapest route
4. Find the fastest route
5. Exit

Pick an option, enter the start and end hub ids (for example H001 and H050), and it
prints the route along with the total cost or time.

## Notes

- The routes are one-way. A route from one hub to another does not create the reverse
  direction unless that reverse route is also listed in routes.csv.
- The network size is small (50 hubs, 100 routes), so a route is computed in well
  under a millisecond.
- Dijkstra works here because all costs and times are non-negative.