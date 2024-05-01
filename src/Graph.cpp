//
// Created by goncalo on 01-05-2024.
//

#include <iostream>
#include <chrono>
#include <climits>
#include "Graph.h"


Graph::Graph() : vertices(), edges() {}

void Graph::addVertex(const Vertex& vertex) {
    vertices.push_back(vertex);
}

void Graph::addEdge(const Edge& edge) {
    int origin = edge.getOrigin();
    int dest = edge.getDestination();
    int numVertices = edges.size();
    int maxId = std::max(origin, dest);
    if (maxId >= numVertices) {
        edges.resize(maxId + 1);
    }
    edges[origin].push_back(edge);
    edges[dest].emplace_back(edge.getReverseEdge());
    //std::cout << "size of edges[" << origin << "] is " << edges[origin].size() << "\n";
}
void Graph::addEdgeWithAttributes(int origin, int destination, double distance) {
    int numVertices = edges.size();
    int maxId = std::max(origin, destination);
    if (maxId >= numVertices) {
        edges.resize(maxId + 1);
    }
    edges[origin].emplace_back(origin, destination, distance);
    edges[destination].emplace_back(destination, origin, distance);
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

const std::vector<Vertex> * Graph::getVertices() const {
    return &vertices;
}

const std::vector<std::vector<Edge>>* Graph::getEdges() const {
    return &edges;
}
void Graph::resizeEdgesVector(size_t numVertices){
    edges.resize(numVertices);
}




