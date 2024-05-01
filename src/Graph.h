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
private:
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
    void addVertex(const Vertex& vertex);

    /**
     * @brief Add an edge to the graph.
     * @param edge Edge to add to the graph
     */
    void addEdge(const Edge& edge);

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
    std::vector<Vertex> getVertices() const;

    /**
     * @brief Get the vector of edges in the graph.
     * @return Vector of edges in the graph
     */
    std::vector<std::vector<Edge>> getEdges() const;
};



#endif //DA2324_PRJ2_G106_GRAPH_H
