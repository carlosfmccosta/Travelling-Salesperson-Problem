//
// Created by goncalo on 01-05-2024.
//

#include "Graph.h"


Graph::Graph() {}

void Graph::addVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}

void Graph::addEdge(const Edge& edge) {
    edges[edge.getOrigin()].push_back(edge);
}

int Graph::numVertices() const {
    return vertices.size();
}

int Graph::numEdges() const {
    int count = 0;
    for (const auto& edgeList : edges) {
        count += edgeList.size();
    }
    return count;
}

std::vector<Vertex> Graph::getVertices() const {
    return vertices;
}

std::vector<std::vector<Edge>> Graph::getEdges() const {
    return edges;
}
