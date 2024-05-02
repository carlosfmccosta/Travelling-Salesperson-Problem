//
// Created by goncalo on 01-05-2024.
//

#include "TSPSolver.h"
#include <iostream>
#include <climits>
#include <chrono>
#include <cmath>
#include <functional>


bool TSPSolver::hasPathToRoot(const Graph& graph, unsigned int currentPos) {
    for(size_t i = 0; i < graph.getEdges()->at(currentPos).size(); i++){
        Edge dest = graph.getEdges()->at(currentPos)[i];
        if(dest.getDestination() == 0){
            return true;
        }
    }
    return false;
}

// Recursive function for backtracking TSP algorithm
void TSPSolver::tspBTRec(const Graph& graph, unsigned int n, unsigned int count, unsigned int currentPos, double currentValue, double &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited) {
    if(currentValue >= minValue) return;
   // std::cout << "N: " << n << " COUNT: " << count << " currentPos: " << currentPos <<" currentValue: " << currentValue << " minValue: " << minValue << " path.size: " << path.size() << " currentPath.size: " << currentPath.size() << " visited.size: " << visited.size() << "\n";
  //  std::cout << "adjacent size of currentPos: " << graph.getEdges()[currentPos].size() << "\n";
    if(count == n && hasPathToRoot(graph, currentPos)){
        currentValue += graph.getEdges()->at(currentPos)[0].getDistance();
        if (currentValue < minValue) {
            minValue = currentValue;
            path = currentPath;
           // std::cout << "New Minimum Value: " << minValue << std::endl;
            //printPath(path);
        }
        return;
    }

    for(size_t i = 0; i < graph.getEdges()->at(currentPos).size();i++){
        Edge dest = graph.getEdges()->at(currentPos)[i];
        if(!visited[dest.getDestination()] && dest.getDistance()){
            visited[dest.getDestination()] = true;
            currentPath.push_back(dest.getDestination());
          // std::cout << "Visiting Node " << dest.getDestination() << " from node " << currentPos << std::endl;
            tspBTRec(graph, n, count + 1, dest.getDestination(), currentValue + dest.getDistance(), minValue, path, currentPath, visited);
            currentPath.pop_back();
            visited[dest.getDestination()] = false;
        }

    }
}

// Function to solve TSP using backtracking algorithm
double TSPSolver::tspBacktracking(const Graph& graph, std::vector<int>& path) {
   // auto start = std::chrono::high_resolution_clock::now();
    unsigned int n = graph.numVertices();
    std::vector<bool> visited(n, false);
    std::vector<int> currentPath = {0};
    path.clear();
    visited[0] = true;
    unsigned int count = 1;
    unsigned int currentPos = 0;
    double currentValue = 0;
    double minValue = INT_MAX;
    tspBTRec(graph, n, count, currentPos, currentValue, minValue, path, currentPath, visited);
   // auto end = std::chrono::high_resolution_clock::now();
   // std::chrono::duration<double> backtracking_duration = end - start;
   // std::cout << " time " << backtracking_duration.count() << "\n";
    return minValue;
}

std::vector<std::vector<Edge>> TSPSolver::prim(Graph& g) {
    MutablePriorityQueue<Vertex> q;
    std::vector<std::vector<Edge>> mstEdges(g.vertices.size()); // Vector to store the adjacency list of the edges in the MST

    // Initialize vertices
    for (Vertex& v : g.vertices) {
        v.visited = false;
        v.dist = MAXFLOAT;
        v.path = nullptr;
    }
    Vertex& r = g.vertices[0];
    r.dist = 0;
    r.visited = true;

    // Insert all vertices into the priority queue
    for (Vertex& v : g.vertices) {
        q.insert(&v);
    }

    while (!q.empty()) {
        Vertex* u = q.extractMin();
        u->visited = true;

        // Traverse adjacent edges
        for (Edge& e : g.edges[u->getId()]) {
            Vertex& v = g.vertices[e.getDestination()];

            if (!v.visited && e.getDistance() < v.dist) {
                v.path = &e; // Update the root of the vertex
                v.dist = (e.getDistance()); // Update the distance
                q.decreaseKey(&v); // Decrease the key in the priority queue
            }
        }
    }

    // Construct the MST vertices vector
    for (Vertex& v : g.vertices) {
        if (v.path) {
            mstEdges[v.getId()].push_back(v.path->getReverseEdge());
            mstEdges[v.path->origin].push_back(*v.path);
        }
    }

    return mstEdges;
}


double TSPSolver::tspTriangular(Graph& g, std::vector<int>& path) {
    const std::vector<std::vector<Edge>>& mst = prim(g);
    std::vector<bool> visited(g.vertices.size(), false);
    preorderWalkRec(mst, 0, visited, path);
    double totalCost = computePathCost(path, g);
    return totalCost;
}

void TSPSolver::preorderWalkRec(const std::vector<std::vector<Edge>>& mst, int currentVertex, std::vector<bool>& visited, std::vector<int>& tour) {
    visited[currentVertex] = true;
    tour.push_back(currentVertex);

    // Sort unvisited nodes for the current vertex based on the MST edges
    std::vector<Edge> sortedEdges = mst[currentVertex];
    std::sort(sortedEdges.begin(), sortedEdges.end(), [](const Edge& e1, const Edge& e2) {
        return e1.getDistance() < e2.getDistance();
    });

    // Visit adjacent vertices recursively
    for (const Edge& edge : sortedEdges) {
        int nextVertex = edge.getDestination();
        if (!visited[nextVertex]) {
            preorderWalkRec(mst, nextVertex, visited, tour);
        }
    }
}


double TSPSolver::computePathCost(const std::vector<int>& path, const Graph& graph) {
    double totalCost = 0.0;

    for (size_t i = 0; i < path.size() - 1; ++i) {
        int currentVertex = path[i];
        int nextVertex = path[i + 1];

        bool foundEdge = false;
        for (const Edge& edge : graph.edges[currentVertex]) {
            if (edge.getDestination() == nextVertex) {
                totalCost += edge.getDistance();
                foundEdge = true;
                break;
            }
        }

        if (!foundEdge) {
            double distance = computeDistance(graph.vertices.at(currentVertex), graph.vertices.at(nextVertex));
            totalCost += distance;
        }
    }

   
    totalCost += computeDistance(graph.vertices.at(path.back()), graph.vertices.at(path.front()));

    return totalCost;
}

double TSPSolver::convertToRadians(double coord) {
    return coord * M_PI / 180.0;
}
double TSPSolver::computeDistance(const Vertex& v1, const Vertex& v2) {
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