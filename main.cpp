#include <iostream>
#include <fstream>
#include <vector>
#include "src/DataManager.h"
#include "src/Graph.h"
bool isHeader(const std::string& line) {
    for (char c : line) {
        if (isalpha(c)) {
            return true;
        }
    }
    return false;
}

using namespace std;
int main() {
    Graph graph;
    DataManager dataManager;
    std::string edgeFilePath = "../dataset/Extra_Fully_Connected_Graphs/edges_25.csv";
    std::string vertexFilePath = "../dataset/Extra_Fully_Connected_Graphs/nodes.csv";
    std::cout << "Hello, World!" << std::endl;
   // std::ifstream fin("../dataset/Toy_Graphs/tourism.csv");

    std::ifstream fin(edgeFilePath);
    if (!fin.is_open()) {
        std::cout << "Failed to open file!" << std::endl;
        return 1;
    }

    std::vector<Edge> edges;
    std::string line;
    if (std::getline(fin, line) && isHeader(line)) {
        std::cout << "Skipping header: " << line << std::endl;
    }
    else {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            return 1;
        }
        edges.push_back(edge);
    }
    while (std::getline(fin, line)) {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            break;
        }
        edges.push_back(edge);
    }

    for (const auto& edge : edges) {
        std::cout << "Origin: " << edge.getOrigin() << ", Destination: " << edge.getDestination()
                  << ", Distance: " << edge.getDistance() << std::endl;
    }
    return 0;
}
