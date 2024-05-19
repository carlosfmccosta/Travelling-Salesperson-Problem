//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_GRAPH_H
#define DA2324_PRJ2_G106_GRAPH_H

#include <vector>
#include "Vertex.h"
#include "Edge.h"
#include "algorithm"
#include <cmath>
#include <unordered_map>
/**
 * @class Graph
 * @brief Represents a graph data structure.
 */

/**
 * @struct pair_hash
 * @brief Custom hash function for std::pair<int, int>.
 */
struct pair_hash {
    std::size_t operator () (const std::pair<int, int>& p) const {
        constexpr std::size_t prime = 999983; // Largest prime smaller than 1000000

        // Calculate the unique index of the edge in a flattened upper triangular matrix
        int smaller = std::min(p.first, p.second);
        int larger = std::max(p.first, p.second);
        std::size_t unique_index = (larger * (larger - 1)) / 2 + smaller;

        // Multiply by a prime number for dispersion
        return unique_index * prime;
    }
};

class Graph {
protected:
    std::vector<Vertex> vertices; ///< Vector to store vertices
    std::vector<std::vector<Edge>> edges; ///< Vector of vectors to store edges
    std::unordered_map<std::pair<int, int>, double, pair_hash> edge_weights; ///< Map to store edge weights

public:
    /**
     * @brief Constructor for Graph class.
     */
    Graph();

    /**
     * @brief Add a vertex to the graph.
     * @param vertex Vertex to add to the graph
     */
    void addVertex(const Vertex &vertex);

    /**
     * @brief Add an edge to the graph.
     * @param edge Edge to add to the graph
     */
    void addEdge(const Edge &edge);

    void addEdgeWithAttributes(int origin, int destination, double distance);

    /**
     * @brief Get the number of vertices in the graph.
     * @return Number of vertices in the graph
     */
    int numVertices() const;

    /**
     * @brief Get the number of edges in the graph.
     * @return Number of edges in the graph
     */
    int numEdges() const;

    /**
     * @brief Get the vector of vertices in the graph.
     * @return Vector of vertices in the graph
     */
    const std::vector<Vertex> *getVertices() const;

    /**
     * @brief Get the vector of edges in the graph.
     * @return Vector of edges in the graph
     */
    const std::vector<std::vector<Edge>> *getEdges() const;

    /**
     * @brief Resizes the edges vector to accommodate the specified number of vertices.
     *
     * This function resizes the edges vector to ensure it has enough space to store edges
     * for the given number of vertices. If the edges vector already has enough capacity,
     * it does nothing.
     *
     * @param numVertices The number of vertices in the graph.
     */
    void resizeEdgesVector(size_t numVertices);

    /**
     * @brief Computes the Haversine distance between two vertices.
     *
     * @param v1 The first vertex.
     * @param v2 The second vertex.
     * @return The distance between the two vertices.
     *
     * Time Complexity: O(1)
     */
    double computeDistance(const Vertex& v1, const Vertex& v2) const;

    /** @brief Converts degrees to radians.
    *
    * This function converts an angle given in degrees to radians.
    *
    * @param coord The angle in degrees.
    * @return The angle in radians.
    *
    * Time Complexity: O(1)
    */
    double convertToRadians(double coord) const;

    /**
     * @brief Finds the weight of an edge between source and target vertices
     * @param source Source vertex
     * @param target Target vertex
     * @return Weight of the edge between source and target vertices
     *
     * Time Complexity: O(1)
     */
    double findEdgeWeight(int source, int target) const;

    friend class TSPSolver;
};

#endif //DA2324_PRJ2_G106_GRAPH_H
