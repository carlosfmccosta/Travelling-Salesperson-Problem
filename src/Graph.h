//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_GRAPH_H
#define DA2324_PRJ2_G106_GRAPH_H

#include <vector>
#include "Vertex.h"
#include "Edge.h"

/**
 * @class Graph
 * @brief Represents a graph data structure.
 */
class Graph {
protected:
    std::vector<Vertex> vertices; ///< Vector to store vertices
    std::vector<std::vector<Edge>> edges; ///< Vector of vectors to store edges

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

    void addEdgeWithAttributes(int origin, int destination, double distance);
    friend class TSPSolver;
};

#endif //DA2324_PRJ2_G106_GRAPH_H
