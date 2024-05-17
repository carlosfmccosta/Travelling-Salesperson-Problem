#include <iostream>
#include <fstream>
#include <vector>
#include "src/DataManager.h"
#include "src/Graph.h"
#include "TSPSolver.h"
#include "Menu.h"
#include "LogStream.h"
#include <chrono>

int main() {
    // Initialize the log stream

/*

    std::string edgeFilePath = "../dataset/Real_World_Graphs/graph2/edges.csv";
    std::string vertexFilePath = "../dataset/Real_World_Graphs/graph2/nodes.csv";

    Graph graph;
    DataManager dataManager;

    auto start = std::chrono::high_resolution_clock::now();
    dataManager.populateFromFiles(&graph, edgeFilePath, vertexFilePath);

    std::vector<int> path;
    auto start = std::chrono::high_resolution_clock::now();
    auto result = tspSolver.tspChristofides(graph, path);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> triangular_duration = end - start;

  //  graph.printVertices();
   // graph.printEdges();
    std:: cout << graph.getEdges()->size();

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> triangular_duration = end - start;
    std::cout << "\n" << triangular_duration.count();
    */


    Menu menu;

    return 0;
}
