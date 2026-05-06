#ifndef PATH_FINDER_H
#define PATH_FINDER_H

#include <map>
#include <string>
#include <vector>
#include <limits>
#include <iostream>

/**
 * @brief Represents a destination (node) in the travel graph.
 *        Each destination has a name and a list of neighboring destinations with distances.
 */
struct Destination {
    std::string name;                                 // Name of the destination
    std::map<std::string, double> neighbors;          // Adjacent destinations and their distances (bidirectional)
};

/**
 * @brief Adds a bidirectional path (edge) between two destinations in the graph.
 *
 * @param graph   The destination graph represented as an adjacency list.
 * @param src     The name of the source destination.
 * @param dest    The name of the target destination.
 * @param distance The distance between the two destinations.
 */
void addPath(std::map<std::string, Destination>& graph,
             const std::string& src,
             const std::string& dest,
             double distance);

/**
 * @brief Finds and displays the shortest path between two destinations using Dijkstra's algorithm.
 *
 * @param graph   The destination graph.
 * @param start   The name of the starting destination.
 * @param end     The name of the target destination.
 */
void findShortestPath(const std::map<std::string, Destination>& graph,
                      const std::string& start,
                      const std::string& end);

/**
 * @brief Computes and displays the shortest paths between all pairs of destinations using the Floyd-Warshall algorithm.
 *
 * @param graph   The destination graph.
 */
void findAllPairsShortestPaths(std::map<std::string, Destination>& graph);

/**
 * @brief Displays a path with its total distance.
 *
 * @param path      Ordered list of destination names along the path.
 * @param distance  Total distance of the path.
 */
void displayPath(const std::vector<std::string>& path, double distance);

#endif // PATH_FINDER_H
