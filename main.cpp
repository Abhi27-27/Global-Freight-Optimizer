#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <fstream>
#include <sstream>
#include <queue>
#include <algorithm>

using namespace std;

// --- Data Structures ---
struct Edge {
    string dest_id;
    double cost;
    double time_hours;
};

struct Hub {
    string id;
    string name;
    string type;
};

// --- Graph Engine ---
class FreightOptimizer {
private:
    unordered_map<string, Hub> hubs;
    unordered_map<string, vector<Edge>> adjList;

    // Helper to print the reconstructed path
    void printPath(const string& start, const string& end, unordered_map<string, string>& parent) {
        if (parent.find(end) == parent.end() && start != end) {
            cout << "No valid route found between these hubs.\n";
            return;
        }
        vector<string> path;
        for (string at = end; at != ""; at = parent[at]) {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());
        
        cout << "\n[ ROUTE CALCULATION ]\n";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << hubs[path[i]].name << " (" << path[i] << ")";
            if (i < path.size() - 1) cout << "  -->  ";
        }
        cout << "\n";
    }

public:
    void addHub(string id, string name, string type) { hubs[id] = {id, name, type}; }
    void addRoute(string src, string dest, double cost, double time) { adjList[src].push_back({dest, cost, time}); }
    
    void displayHubs() {
        cout << "\n--- GLOBAL FREIGHT HUBS ---\n";
        for (const auto& pair : hubs) {
            cout << pair.first << " : " << pair.second.name << " [" << pair.second.type << "]\n";
        }
    }

    // 1. BFS for Fewest Transfers
    void findFewestTransfers(string start, string end) {
        if (hubs.find(start) == hubs.end() || hubs.find(end) == hubs.end()) {
            cout << "Invalid Hub IDs.\n"; return;
        }

        queue<string> q;
        unordered_set<string> visited;
        unordered_map<string, string> parent;

        q.push(start);
        visited.insert(start);
        parent[start] = "";

        while (!q.empty()) {
            string current = q.front();
            q.pop();

            if (current == end) break;

            for (const Edge& neighbor : adjList[current]) {
                if (visited.find(neighbor.dest_id) == visited.end()) {
                    visited.insert(neighbor.dest_id);
                    parent[neighbor.dest_id] = current;
                    q.push(neighbor.dest_id);
                }
            }
        }
        cout << "\nOptimization: FEWEST TRANSFERS (BFS)";
        printPath(start, end, parent);
    }

    // 2. Dijkstra for Cost or Time
    void findOptimalRoute(string start, string end, bool optimizeTime) {
        if (hubs.find(start) == hubs.end() || hubs.find(end) == hubs.end()) {
            cout << "Invalid Hub IDs.\n"; return;
        }

        unordered_map<string, double> minWeight;
        for (const auto& pair : hubs) minWeight[pair.first] = 1e9; // Initialize to infinity
        unordered_map<string, string> parent;
        
        // priority_queue stores {current_weight_sum, current_node_id}
        priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;

        minWeight[start] = 0;
        pq.push({0, start});
        parent[start] = "";

        while (!pq.empty()) {
            double current_weight = pq.top().first;
            string current_node = pq.top().second;
            pq.pop();

            if (current_node == end) break;
            if (current_weight > minWeight[current_node]) continue;

            for (const Edge& edge : adjList[current_node]) {
                double weight = optimizeTime ? edge.time_hours : edge.cost;
                double new_weight = current_weight + weight;

                if (new_weight < minWeight[edge.dest_id]) {
                    minWeight[edge.dest_id] = new_weight;
                    parent[edge.dest_id] = current_node;
                    pq.push({new_weight, edge.dest_id});
                }
            }
        }

        cout << "\nOptimization: " << (optimizeTime ? "FASTEST TIME" : "CHEAPEST COST") << " (Dijkstra)";
        printPath(start, end, parent);
        if (minWeight[end] != 1e9) {
            if (optimizeTime) cout << "Total Time: " << minWeight[end] << " hours\n";
            else cout << "Total Cost: $" << minWeight[end] << "\n";
        }
    }
};

// --- CSV Parsing ---

// Strips trailing '\r' (from Windows-style CRLF line endings) and any
// surrounding whitespace from a field. Without this, files saved with
// \r\n endings leave a stray '\r' on the last field of every line,
// which silently breaks string comparisons/lookups (e.g. hub IDs).
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void loadData(FreightOptimizer& network) {
    ifstream hubFile("hubs.csv");
    if (!hubFile.is_open()) {
        cout << "Warning: could not open hubs.csv\n";
    }
    string line, id, name, type;
    while (getline(hubFile, line)) {
        if (trim(line).empty()) continue; // skip blank lines
        stringstream ss(line);
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, type, ',');
        network.addHub(trim(id), trim(name), trim(type));
    }

    ifstream routeFile("routes.csv");
    if (!routeFile.is_open()) {
        cout << "Warning: could not open routes.csv\n";
    }
    string src, dest, costStr, timeStr;
    while (getline(routeFile, line)) {
        if (trim(line).empty()) continue; // skip blank lines
        stringstream ss(line);
        getline(ss, src, ',');
        getline(ss, dest, ',');
        getline(ss, costStr, ',');
        getline(ss, timeStr, ',');
        network.addRoute(trim(src), trim(dest), stod(trim(costStr)), stod(trim(timeStr)));
    }
    cout << "System initialized. Data loaded successfully.\n";
}

// --- Main Execution & CLI ---
int main() {
    FreightOptimizer network;
    loadData(network);

    int choice;
    string start, end;

    while (true) {
        cout << "\n=====================================";
        cout << "\nGLOBAL FREIGHT OPTIMIZER TERMINAL";
        cout << "\n=====================================\n";
        cout << "1. Display Hub Network\n";
        cout << "2. Find Route (Fewest Transfers)\n";
        cout << "3. Find Route (Cheapest Cost)\n";
        cout << "4. Find Route (Fastest Time)\n";
        cout << "5. Exit\n";
        cout << "Select operation: ";
        cin >> choice;

        if (choice == 1) {
            network.displayHubs();
        } else if (choice >= 2 && choice <= 4) {
            cout << "Enter Source Hub ID (e.g., H001): "; cin >> start;
            cout << "Enter Destination Hub ID: "; cin >> end;

            if (choice == 2) network.findFewestTransfers(start, end);
            else if (choice == 3) network.findOptimalRoute(start, end, false); // False = Optimize Cost
            else if (choice == 4) network.findOptimalRoute(start, end, true);  // True = Optimize Time
        } else if (choice == 5) {
            cout << "Shutting down system...\n";
            break;
        } else {
            cout << "Invalid selection. Try again.\n";
        }
    }
    return 0;
}