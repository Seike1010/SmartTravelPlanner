#include "path_finder.h"
#include <set>
#include <queue>
#include <iomanip>
#include <algorithm>

using namespace std;

// Step 1: Add a bidirectional path between two destinations
void addPath(map<string, Destination>& graph,
             const string& src,
             const string& dest,
             double distance) {
    // Ensure both nodes exist in the graph
    graph[src].name = src;
    graph[dest].name = dest;

    // Add edges in both directions
    graph[src].neighbors[dest] = distance;
    graph[dest].neighbors[src] = distance;

    cout << "Path added: " << src << " <-> " << dest
         << " (Distance: " << distance << ")\n";
}

// Step 2: Find the shortest path between two destinations using Dijkstra's algorithm
void findShortestPath(const map<string, Destination>& graph,
                      const string& start,
                      const string& end) {
    //Validate input nodes
    if (graph.find(start) == graph.end() || graph.find(end) == graph.end()) {
        cerr << "Error: Start or end destination not found!\n";
        return;
    }

    //Initialize distance and previous node maps
    map<string, double> distances;
    map<string, string> previous;
    set<string> visited;

    // Min-heap priority queue: (distance, node)
    priority_queue<pair<double, string>,
                   vector<pair<double, string>>,
                   greater<pair<double, string>>> pq;

    //Set initial distances to infinity, except for start
    for (const auto& [name, _] : graph) {
        distances[name] = numeric_limits<double>::infinity();
    }
    distances[start] = 0;
    pq.push({0, start});

    //Dijkstra main loop
    while (!pq.empty()) {
        auto [currentDist, current] = pq.top();
        pq.pop();

        if (visited.count(current)) continue;
        visited.insert(current);

        // Early termination if destination is reached
        if (current == end) break;

        //Explore neighbors
        for (const auto& [neighbor, dist] : graph.at(current).neighbors) {
            double newDist = currentDist + dist;
            if (newDist < distances[neighbor]) {
                distances[neighbor] = newDist;
                previous[neighbor] = current;
                pq.push({newDist, neighbor});
            }
        }
    }

    // Step 2.6: Reconstruct the path from end to start
    vector<string> path;
    for (string at = end; !at.empty(); at = previous[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());

    // Step 2.7: Display results
    if (distances[end] != numeric_limits<double>::infinity()) {
        displayPath(path, distances[end]);
    } else {
        cout << "No path exists between " << start << " and " << end << "!\n";
    }
}

// Step 3: Compute all-pairs shortest paths using Floyd-Warshall algorithm
void findAllPairsShortestPaths(map<string, Destination>& graph) {
    //Initialize distance matrix
    map<string, map<string, double>> dist;
    for (const auto& [u, _] : graph) {
        for (const auto& [v, _] : graph) {
            dist[u][v] = (u == v) ? 0 : numeric_limits<double>::infinity();
        }
    }

    //Set initial edge distances
    for (const auto& [u, node] : graph) {
        for (const auto& [v, d] : node.neighbors) {
            dist[u][v] = d;
        }
    }

    //Main Floyd-Warshall loop (triple-nested)
    for (const auto& [k, _] : graph) {
        for (const auto& [i, _] : graph) {
            for (const auto& [j, _] : graph) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    //Print all computed shortest paths
    cout << "\n=== All Pairs Shortest Paths ===\n";
    for (const auto& [i, row] : dist) {
        for (const auto& [j, d] : row) {
            if (i != j) {
                cout << i << " -> " << j << ": "
                     << fixed << setprecision(1) << d << " km\n";
            }
        }
    }
}

// Step 4: Display a path and its total distance
void displayPath(const vector<string>& path, double distance) {
    cout << "\n=== Shortest Path Found ===\n";
    cout << "Total distance: " << fixed << setprecision(1) << distance << " km\n";
    cout << "Path: ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i != 0) cout << " -> ";
        cout << path[i];
    }
    cout << "\n";
}
