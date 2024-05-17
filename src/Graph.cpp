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


    double distance = edge.getDistance();
    edge_weights[{origin, dest}] = distance;
    edge_weights[{dest, origin}] = distance;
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


double Graph::findEdgeWeight(int source, int target)const {
    // Check if there's an edge between source and target
    auto it = edge_weights.find(std::make_pair(source, target));

    // If found, return the weight
    if (it != edge_weights.end()) {
        return it->second;
    }
 //   std::cout << "(" << source << "," << target << ") not found\n";
    // If not found, compute the Haversine distance
    return computeDistance(vertices[source], vertices[target]);
}


double Graph::convertToRadians(double coord) const {
    return coord * M_PI / 180.0;
}
double Graph::computeDistance(const Vertex &v1, const Vertex &v2) const {
    double lat1 = v1.latitude;
    double lon1 = v1.longitude;
    double lat2 = v2.latitude;
    double lon2 = v2.longitude;

    double rad_lat1 = convertToRadians(lat1);
    double rad_lon1 = convertToRadians(lon1);
    double rad_lat2 = convertToRadians(lat2);
    double rad_lon2 = convertToRadians(lon2);

    double delta_lat = rad_lat2 - rad_lat1;
    double delta_lon = rad_lon2 - rad_lon1;

    double a = std::sin(delta_lat / 2) * std::sin(delta_lat / 2) +
               std::cos(rad_lat1) * std::cos(rad_lat2) *
               std::sin(delta_lon / 2) * std::sin(delta_lon / 2);
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));

    double earth_radius = 6371000.0;
    return earth_radius * c;
}
