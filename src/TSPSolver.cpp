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
    auto it = graph.edge_weights.find(std::make_pair(currentPos, root));
    return it != graph.edge_weights.end();
}

// Recursive function for backtracking TSP algorithm
void TSPSolver::tspBTRec(const Graph& graph, unsigned int startIndex, unsigned int n, unsigned int count, unsigned int currentPos, double currentValue, double &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited) {
    if(currentValue >= minValue) return;
   // std::cout << "N: " << n << " COUNT: " << count << " currentPos: " << currentPos <<" currentValue: " << currentValue << " minValue: " << minValue << " path.size: " << path.size() << " currentPath.size: " << currentPath.size() << " visited.size: " << visited.size() << "\n";
  //  std::cout << "adjacent size of currentPos: " << graph.getEdges()[currentPos].size() << "\n";
    if(count == n && hasPathToRoot(graph, startIndex, currentPos)){
        currentValue += graph.findEdgeWeight(currentPos, startIndex);
        //Allows different Roots (root 0 is still O(1) due to the edges being ordered in the files given)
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
        // Traverse edges
        for(size_t i = 0; i < g.vertices.size(); i++){
            if(i == u->getId())continue;
            Vertex& v = g.vertices[i];
            double v_distance = g.findEdgeWeight(u->getId(), i);
            //std::cout << "Distance from " << u->getId() << " to " << i << " is " << v_distance << "\n";
            if (!v.visited && v_distance < v.dist) {
               // std::cout << v.getId() << " not visited\n";
                std::shared_ptr<Edge> e = std::make_shared<Edge>(u->getId(), i, v_distance);
                v.path = e; // Update the root of the vertex
                v.dist = (e->getDistance()); // Update the distance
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
    /*
    for(int i = 0; i < mst.size(); i++){
        std::cout << "Vertex " << i << "  ";
        for(int j = 0; j < mst[i].size(); j++){
            std::cout << "connected to " << mst[i][j].getDestination() << " with weight " <<mst[i][j].getDistance() << " " ;
        }
        std::cout << "\n";
    }*/
    preorderWalkRec(mst, startIndex, visited, path);

   // std::cout << "size of path is " << path.size();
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
        double tmp = totalCost;
            totalCost += graph.findEdgeWeight(currentVertex, nextVertex);
    }
    return totalCost;
}

std::shared_ptr<Edge> TSPSolver::findNearestOddNeighbor(const Graph& graph, const std::vector<int>* odd_vertices, int origin) {
    double min_distance = INT_MAX;
    std::shared_ptr<Edge> min_edge = nullptr;

    for (int target : *odd_vertices) {
        if (target != origin && !graph.vertices[target].visited) {
            double distance = graph.findEdgeWeight(origin, target);
            if (distance < min_distance) {
                min_distance = distance;
                min_edge = std::make_shared<Edge>(origin, target, distance);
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
            std::shared_ptr<Edge> nearest_neighbor = findNearestOddNeighbor(graph, &odd_vertices, vertex);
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
            //std::cout << "Computing Path from " << i << " to " << i+1 << " BEFORE: " << totalCost << " NOW ";
            path_final.push_back(nextVertex);
            visited[nextVertex] = true;
            totalCost += graph.findEdgeWeight(currentVertex, nextVertex);
            //std::cout << totalCost << "\n";
        }
    }


    //std::cout << "Computing Path from " << path_final.back() << " to " << path_final.front() << " BEFORE: " << totalCost << " NOW ";
    totalCost += graph.findEdgeWeight(path_final.back(), path_final.front());
    //std::cout << totalCost << "\n\n";
    return totalCost;
}

// Function to solve TSP using Nearest Neighbor algorithm
double TSPSolver::tspNearestNeighbor(const Graph& graph, std::vector<int>& path, const std::string& startVert) {
    int startIndex = std::stoi(startVert);
    if (startIndex < 0 || startIndex >= graph.vertices.size()) return -1;

    unsigned int n = graph.numVertices();
    std::vector<bool> visited(n, false);
    path.clear();
    path.push_back(startIndex);
    visited[startIndex] = true;
    double totalCost = 0.0;
    int currentPos = startIndex;

    for (unsigned int i = 1; i < n; ++i) {
        double nearestDist = DBL_MAX;
        int nearestVertex = -1;

        for (unsigned int j = 0; j < n; ++j) {
            if (!visited[j] && j != currentPos) {
                double dist = graph.findEdgeWeight(currentPos, j);
                if (dist < nearestDist) {
                    nearestDist = dist;
                    nearestVertex = j;
                }
            }
        }

        if (nearestVertex != -1) {
            visited[nearestVertex] = true;
            path.push_back(nearestVertex);
            totalCost += nearestDist;
            currentPos = nearestVertex;
        }
    }

    totalCost += graph.findEdgeWeight(currentPos, startIndex);
    path.push_back(startIndex);

    return totalCost;
}













const Edge* TSPSolver::findNearestOddNeighbor_RealWorld(const Graph& graph, const std::vector<int>* odd_vertices, int origin){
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


std::vector<std::vector<Edge>> TSPSolver::prim_RealWorld(Graph& g, unsigned int startIndex) {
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
                v.path = std::make_shared<Edge>(e);// Update the root of the vertex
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


std::vector<std::vector<Edge>> TSPSolver::findMWPM_RealWorld(Graph& graph, const std::vector<std::vector<Edge>>& mst){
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
            const Edge* nearest_neighbor = findNearestOddNeighbor_RealWorld(graph, &odd_vertices, vertex);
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






double TSPSolver::tspChristofides_RealWorld(Graph& g, std::vector<int>& path,const std::string& startVert) {
    int startIndex = stoi(startVert);
    if(startIndex < 0 || startIndex >= g.vertices.size())return -1;

    std::vector<std::vector<Edge>> mst = prim_RealWorld(g, startIndex);

    if (mst.size() < g.vertices.size() - 1) return -1;

    std::vector<std::vector<int>> result;
    const std::vector<std::vector<Edge>>& mwpm = findMWPM_RealWorld(g, mst);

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
    if (findEulerianTour_RealWorld(g, mst, result, startIndex)) {
        std::vector<int> result1 = result[0];
        double totalCost = computePathCostEuler(result1, path, g, startIndex);
        return totalCost;
    } else return -1;
}






bool TSPSolver::findEulerianTour_RealWorld(const Graph& originalGraph, std::vector<std::vector<Edge>>& eulerian_graph, std::vector<std::vector<int>>& paths, unsigned int startIndex) {
    std::stack<int> stack;
    std::vector<int> currentPath;
    stack.push((int)startIndex);
    currentPath.push_back(startIndex);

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
            stack.pop();
            if (currentPath.size() > 1) {
                int last_vertex = currentPath.back();
                bool edge_exists = false;

                for (const Edge& edge : originalGraph.edges[last_vertex]) {
                    if (edge.getDestination() == current_vertex) {
                        edge_exists = true;
                        break;
                    }
                }

                if (!edge_exists) {
                    //if we cant connect the vertex were adding to the current path, we save that path and start a new one
                    paths.push_back(currentPath);
                    currentPath.clear();
                }
            }

            currentPath.push_back(current_vertex);
        }
    }

    if (!currentPath.empty()) {
        paths.push_back(currentPath);
    }

    // Trying to connect the separate paths
    while (paths.size() > 1) {
        bool connected = false;

        for (size_t i = 0; i < paths.size(); ++i) {
            for (size_t j = i + 1; j < paths.size(); ++j) {
                int end1 = paths[i].back();
                int start2 = paths[j].front();
                int end2 = paths[j].back();
                int start1 = paths[i].front();

                // Check if there's an edge from end1 to start2
                bool edge_exists = false;
                for (const Edge& edge : originalGraph.edges[end1]) {
                    if (edge.getDestination() == start2) {
                        edge_exists = true;
                        break;
                    }
                }

                if (edge_exists) {
                    paths[i].insert(paths[i].end(), paths[j].begin(), paths[j].end());
                    paths.erase(paths.begin() + j);
                    connected = true;
                    break;
                }

                // Check if there's an edge from end2 to start1
                edge_exists = false;
                for (const Edge& edge : originalGraph.edges[end2]) {
                    if (edge.getDestination() == start1) {
                        edge_exists = true;
                        break;
                    }
                }

                if (edge_exists) {
                    paths[j].insert(paths[j].end(), paths[i].begin(), paths[i].end());
                    paths.erase(paths.begin() + i);
                    connected = true;
                    break;
                }
            }

            if (connected) {
                break;
            }
        }

        if (!connected) {
            return false;
        }
    }

    return true;
}
