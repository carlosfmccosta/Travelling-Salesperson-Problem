//
// Created by goncalo on 01-05-2024.
//

#include <iostream>
#include "Graph.h"


Graph::Graph() : vertices(), edges() {}

void Graph::addVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}

void Graph::addEdge(const Edge& edge) {
    int origin = edge.getOrigin();
    int numVertices = edges.size();
    if (origin >= numVertices) {
        edges.resize(origin + 1);
    }
    edges[origin].push_back(edge);
    //std::cout << "size of edges[" << origin << "] is " << edges[origin].size() << "\n";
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
