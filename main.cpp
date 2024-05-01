#include <iostream>
#include <fstream>
#include <vector>
#include "src/DataManager.h"
#include "src/Graph.h"
#include "TSPSolver.h"


void printPath(const std::vector<int>& path) {
    std::cout << "Path: ";
    for(const auto& vertex : path) {
        std::cout << vertex << " ";
    }
    std::cout << std::endl;
}

using namespace std;
int main() {
   // std::string edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_25.csv";
    std::string edgeFilePath = "../dataset/Toy_Graphs/stadiums.csv";
    Graph graph;
    DataManager dataManager;
    TSPSolver tspSolver;
    dataManager.populateFromFiles(&graph, edgeFilePath);
    std::vector<int> path;
    std::cout << "BEGGINIGN";
    double result = tspSolver.tspBacktracking(graph, path);
    cout << "Result: " <<result << "\n";
    printPath(path);
    return 0;
}
