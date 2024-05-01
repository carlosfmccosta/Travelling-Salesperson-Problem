//
// Created by goncalo on 01-05-2024.
//

#include "TSPSolver.h"
#include <iostream>
#include <climits>
#include <chrono>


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
