#include <iostream>
#include <fstream>
#include <vector>
#include "src/DataManager.h"
#include "src/Graph.h"
#include "TSPSolver.h"
#include <chrono>

void printPath(const std::vector<int>& path) {
    std::cout << "Path: ";
    for(const auto& vertex : path) {
        std::cout << vertex << " ";
    }
    std::cout << std::endl;
}

using namespace std;
int main() {
    std::string edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_50.csv";
  //  std::string vertexFilePath = "../dataset/Real_World_Graphs/graph3/nodes.csv";

    Graph graph;
    DataManager dataManager;
    TSPSolver tspSolver;

    // Populate the graph from the edge file
    dataManager.populateFromFiles(&graph, edgeFilePath);

    // Solve TSP using the triangular inequality approximation
    std::vector<int> path;
    auto start = std::chrono::high_resolution_clock::now();
    auto result = tspSolver.tspChristofides(graph, path);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> triangular_duration = end - start;

    // Print results
    std::cout << "Triangular TSP Result: " << result << std::endl;
    std::cout << "Triangular TSP Path: ";
    printPath(path);
    std::cout << "\n path size" << path.size() << "\n";
    std::cout << "Time taken for Triangular TSP: " << triangular_duration.count() << " seconds" << std::endl;
    return 0;
}