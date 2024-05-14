//
// Created by goncalo on 01-05-2024.
//

#include "DataManager.h"


void DataManager::populateFromFiles(Graph* graph, const std::string& edgeFilePath, const std::string& vertexFilePath, const std::string numVert) {
    if (!vertexFilePath.empty()) {
        populateFromEdgeFile(edgeFilePath, graph);
        populateFromVertexFile(vertexFilePath, graph,numVert);
    } else {
        populateFromEdgeOnly(edgeFilePath, graph);
    }
}

bool DataManager::isHeader(const std::string& line) {
    for (char c : line) {
        if (isalpha(c)) {
            return true;
        }
    }
    return false;
}

void DataManager::populateFromEdgeFile(const std::string& filePath, Graph* graph) {
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return;
    }

    std::string line;
    // Check and skip header if it exists
    if (std::getline(fin, line) && isHeader(line)) {
        //std::cout << "Skipping header: " << line << std::endl;
    }
    else {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            return;
        }
        graph->addEdge(edge);
        //std::cout << "Added edge: " << edge.getOrigin() << " -> " << edge.getDestination() << " (Distance: " << edge.getDistance() << ")" << std::endl;
    }
    // Read remaining lines
    while (std::getline(fin, line)) {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            break;
        }
        graph->addEdge(edge);
       // std::cout << "Added edge: " << edge.getOrigin() << " -> " << edge.getDestination() << " (Distance: " << edge.getDistance() << ")" << std::endl;
    }

    fin.close();
}

void DataManager::populateFromVertexFile(const std::string& filePath, Graph* graph,const std::string numVert) {
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return;
    }

    std::string line;
    // Check and skip header if it exists
    if (std::getline(fin, line) && isHeader(line)) {
       // std::cout << "Skipping header: " << line << std::endl;
    }
    else {
        std::istringstream iss(line);
        Vertex vertex;
        if (!(iss >> vertex)) {
            std::cerr << "Error reading vertex data!" << std::endl;
            return;
        }

        if (std::to_string(vertex.getId()) == numVert) {
            return;
        }
        graph->addVertex(vertex);
      //  std::cout << "Added vertex: " << vertex.getId() << " (Longitude: " << vertex.getLongitude() << ", Latitude: " << vertex.getLatitude() << ")" << std::endl;
    }

    // Read remaining lines
    while (std::getline(fin, line)) {
        std::istringstream iss(line);
        Vertex vertex;
        if (!(iss >> vertex)) {
            std::cerr << "Error reading vertex data!" << std::endl;
            break;
        }
        if (std::to_string(vertex.getId()) == numVert) {
            return;
        }
        graph->addVertex(vertex);
        //std::cout << "Added vertex: " << vertex.getId() << " (Longitude: " << vertex.getLongitude() << ", Latitude: " << vertex.getLatitude() << ")" << std::endl;
    }

    fin.close();
}


void DataManager::populateFromEdgeOnly(const std::string& filePath, Graph* graph) {
    int maxNodeId = -1;
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return;
    }

    std::string line;
    // Check and skip header if it exists
    if (std::getline(fin, line) && isHeader(line)) {
       // std::cout << "Skipping header: " << line << std::endl;
    }
    else {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            return;
        }
        graph->addEdge(edge);
    }

    // Read remaining lines
    while (std::getline(fin, line)) {
        std::istringstream iss(line);
        Edge edge;
        if (!(iss >> edge)) {
            std::cerr << "Error reading edge data!" << std::endl;
            break;
        }
        graph->addEdge(edge);
        maxNodeId = std::max(std::max(maxNodeId, edge.getOrigin()), edge.getDestination());
    }

    fin.close();
    // Add dummy vertices with ID from 0 to maxNodeId
    for (int i = 0; i <= maxNodeId; ++i) {
        graph->addVertex(Vertex(i, 0.0, 0.0));
    }
}

