//
// Created by goncalo on 01-05-2024.
//

#include "TSPSolver.h"
#include <iostream>
#include <climits>
#include <cmath>
#include <stack>
#include <cfloat>

bool TSPSolver::hasPathToRoot(const Graph& graph, unsigned int root, unsigned int currentPos) {
    for(size_t i = 0; i < graph.getEdges()->at(currentPos).size(); i++){
        Edge dest = graph.getEdges()->at(currentPos)[i];
        if(dest.getDestination() == root){
            return true;
        }
    }
    return false;
}

// Recursive function for backtracking TSP algorithm
void TSPSolver::tspBTRec(const Graph& graph, unsigned int startIndex, unsigned int n, unsigned int count, unsigned int currentPos, double currentValue, double &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited) {
    if(currentValue >= minValue) return;
   // std::cout << "N: " << n << " COUNT: " << count << " currentPos: " << currentPos <<" currentValue: " << currentValue << " minValue: " << minValue << " path.size: " << path.size() << " currentPath.size: " << currentPath.size() << " visited.size: " << visited.size() << "\n";
  //  std::cout << "adjacent size of currentPos: " << graph.getEdges()[currentPos].size() << "\n";
    if(count == n && hasPathToRoot(graph, startIndex, currentPos)){

        //Allows different Roots (root 0 is still O(1) due to the edges being ordered in the files given)
        for(auto dest : graph.getEdges()->at(currentPos)){
            if(dest.getDestination() == startIndex){
                currentValue += dest.getDistance();
                break;
            }
        }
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
            tspBTRec(graph, startIndex, n, count + 1, dest.getDestination(), currentValue + dest.getDistance(), minValue, path, currentPath, visited);
            currentPath.pop_back();
            visited[dest.getDestination()] = false;
        }

    }
}

// Function to solve TSP using backtracking algorithm
double TSPSolver::tspBacktracking(const Graph& graph, std::vector<int>& path,const std::string& startVert) {
    path.clear();
    int startIndex = stoi(startVert);
    if(startIndex < 0 || startIndex >= graph.vertices.size())return -1;
    unsigned int n = graph.numVertices();
    std::vector<bool> visited(n, false);
    std::vector<int> currentPath = {startIndex};
    visited[startIndex] = true;
    unsigned int count = 1;
    unsigned int currentPos = startIndex;
    double currentValue = 0;
    double minValue = INT_MAX;
    tspBTRec(graph, startIndex, n, count, currentPos, currentValue, minValue, path, currentPath, visited);
   // auto end = std::chrono::high_resolution_clock::now();
   // std::chrono::duration<double> backtracking_duration = end - start;
   // std::cout << " time " << backtracking_duration.count() << "\n";
    return minValue;
}
//int i = 0;
std::vector<std::vector<Edge>> TSPSolver::prim(Graph& g, unsigned int startIndex) {
    MutablePriorityQueue<Vertex> q;
    std::vector<std::vector<Edge>> mstEdges(g.vertices.size()); // Vector to store the adjacency list of the edges in the MST
    // Initialize vertices
    for (Vertex& v : g.vertices) {
        v.visited = false;
        v.dist = FLT_MAX;
        v.path = nullptr;
    }
    Vertex& r = g.vertices[startIndex];
    r.dist = 0;
    r.visited = true;

    // Insert all vertices into the priority queue
    for (Vertex& v : g.vertices) {
        q.insert(&v);
    }

    while (!q.empty()) {
        Vertex* u = q.extractMin();
        u->visited = true;
        //std::cout << i++ << " vertex id : " << u->getId() << "\n";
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


double TSPSolver::tspTriangular(Graph& g, std::vector<int>& path,const std::string startVert) {
    int startIndex = stoi(startVert);
    if(startIndex < 0 || startIndex >= g.vertices.size())return -1;

    const std::vector<std::vector<Edge>>& mst = prim(g, startIndex);
    std::vector<bool> visited(g.vertices.size(), false);
    preorderWalkRec(mst, startIndex, visited, path);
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

    for (size_t i = 0; i < path.size(); ++i) {
        int currentVertex = path[i];
        int nextVertex;
        if(i == path.size() - 1) nextVertex = path[0];
        else nextVertex = path[i + 1];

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

const Edge* TSPSolver::findNearestOddNeighbor(const Graph& graph, const std::vector<int>* odd_vertices, int origin){
    double min_distance = INT_MAX;
    const Edge* min_edge = nullptr;
    for(auto& edge : graph.edges[origin]){
        int target = edge.getDestination();
        auto it = std::find(odd_vertices->begin(), odd_vertices->end(), target);
        if((!graph.vertices[target].visited) && (it != odd_vertices->end())){
            if(edge.distance < min_distance){
                min_distance = edge.distance;
                min_edge = &edge;
            }
        }
    }
    return min_edge;
}

std::vector<std::vector<Edge>> TSPSolver::findMWPM(Graph& graph, const std::vector<std::vector<Edge>>& mst){
    std::vector<int> odd_vertices;
    for(auto vertex_adj : mst){
        if(vertex_adj.size() % 2 != 0){
            //vertex_id is the source vertex of the edge. We use [0] to get it, but every edge in vertex_adj has the same source
            int vertex_id = vertex_adj[0].origin;
            odd_vertices.push_back(vertex_id);
            graph.vertices[vertex_id].visited = false;
        }
    }
    std::vector<std::vector<Edge>> mwpm(graph.vertices.size());
    for(auto vertex: odd_vertices){
        if(!graph.vertices[vertex].visited){
            const Edge* nearest_neighbor = findNearestOddNeighbor(graph, &odd_vertices, vertex);
            if(nearest_neighbor != nullptr){
                mwpm[vertex].push_back(*nearest_neighbor);
                mwpm[nearest_neighbor->getDestination()].push_back(nearest_neighbor->getReverseEdge());
                graph.vertices[vertex].visited = true;
                graph.vertices[nearest_neighbor->getDestination()].visited = true;
            }
        }
    }/*
    for(int i = 0; i < mwpm.size(); i++){
        std::cout << "Vertex " << i << "  ";
        for(int j = 0; j < mwpm[i].size(); j++){
            std::cout << "connected to " << mwpm[i][j].getDestination() << " ";
        }
        std::cout << "\n";
    }*/
    return mwpm;
}

void TSPSolver::findEulerianTour(std::vector<std::vector<Edge>>& eulerian_graph, std::vector<int>& path, unsigned int startIndex) {
    std::stack<int> stack;
    stack.push((int)startIndex);

    while (!stack.empty()) {
        int current_vertex = stack.top();
        if (!eulerian_graph[current_vertex].empty()) {
            int next_vertex = eulerian_graph[current_vertex].back().getDestination();
            stack.push(next_vertex);
            auto edge_to_remove = std::find_if(eulerian_graph[next_vertex].begin(), eulerian_graph[next_vertex].end(), [&](const Edge& edge) {
                return edge.getDestination() == current_vertex;
            });

            if (edge_to_remove != eulerian_graph[next_vertex].end()) {
                eulerian_graph[next_vertex].erase(edge_to_remove);
            }
            eulerian_graph[current_vertex].pop_back();
        } else {
            path.push_back(current_vertex);
            stack.pop();
        }
    }
    std::reverse(path.begin(), path.end());
}

double TSPSolver::tspChristofides(Graph& g, std::vector<int>& path,const std::string& startVert) {
    int startIndex = stoi(startVert);
    if(startIndex < 0 || startIndex >= g.vertices.size())return -1;

    std::vector<std::vector<Edge>> mst = prim(g, startIndex);
    std::vector<int> result;
    const std::vector<std::vector<Edge>>& mwpm = findMWPM(g, mst);

    for(int i = 0; i < g.vertices.size(); i++){
        if(mwpm[i].size() > 0)
        mst[i].push_back(mwpm[i][0]);
    }
/*
    for(int i = 0; i < mst.size(); i++){
        std::cout << "Vertex " << i << "  ";
        for(int j = 0; j < mst[i].size(); j++){
            std::cout << "connected to " << mst[i][j].getDestination() << " ";
        }
        std::cout << "\n";
    }*/
    findEulerianTour(mst, result, startIndex);
    double totalCost = computePathCostEuler(result, path, g, startIndex);
    return totalCost;
}


double TSPSolver::computePathCostEuler(const std::vector<int>& path, std::vector<int>& path_final, const Graph& graph, unsigned int startIndex) {
    double totalCost = 0.0;
    std::vector<bool> visited(graph.vertices.size(), false);
    visited[startIndex] = true;
    path_final.push_back((int)startIndex);
    for (size_t i = 0; i < path.size() - 1; ++i) {
        int currentVertex = path[i];
        int nextVertex = path[i + 1];
        if(!visited[nextVertex]) {
            //std::cout << "Computing Path from " << currentVertex << " to " << nextVertex << " BEFORE: " << totalCost << " NOW ";
            path_final.push_back(nextVertex);
            visited[nextVertex] = true;
            bool foundEdge = false;
            for (const Edge &edge: graph.edges[currentVertex]) {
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
            std::cout << totalCost << "\n";
        }
    }

    bool foundEdge = false;
    //std::cout << "Computing Path from " << path_final.back() << " to " << path_final.front() << " BEFORE: " << totalCost << " NOW ";
    for (const Edge &edge: graph.edges[path_final.back()]) {
        if (edge.getDestination() == path_final.front()) {
            totalCost += edge.getDistance();
            foundEdge = true;
            break;
        }
    }

    if (!foundEdge) {
        double distance = computeDistance(graph.vertices.at(path_final.back()), graph.vertices.at(path_final.front()));
        totalCost += distance;
    }
    //std::cout << totalCost << "\n\n";
    return totalCost;
}