//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_DATAMANAGER_H
#define DA2324_PRJ2_G106_DATAMANAGER_H


#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Graph.h"

/**
 * @class DataManager
 * @brief Manages data loading and population of a graph from files.
 */
class DataManager {
public:
    /**
     * @brief Populate the graph from edge and vertex files.
     * @param graph Graph object to populate
     * @param edgeFilePath File path of the edge data
     * @param vertexFilePath File path of the vertex data
     */
    void populateFromFiles(Graph* graph, const std::string& edgeFilePath, const std::string& vertexFilePath = "", std::string numVert="-1");

private:

    /**
     * @brief Check if a line is a header.
     * @param line Line to be checked
     * @return True if the line is a header, false otherwise
     */
    bool isHeader(const std::string& line);

    /**
     * @brief Populate the graph from an edge file.
     * @param filePath File path of the edge data
     * @param graph Graph object to populate
     */
    void populateFromEdgeFile(const std::string& filePath, Graph* graph);

    /**
     * @brief Populate the graph from a vertex file.
     * @param filePath File path of the vertex data
     * @param graph Graph object to populate
     */
    void populateFromVertexFile(const std::string& filePath, Graph* graph,  std::string numVert);

    /**
     * @brief Populate the graph using only an edge file.
     * @param filePath File path of the edge data
     * @param graph Graph object to populate
     */
    void populateFromEdgeOnly(const std::string& filePath, Graph* graph);
};


#endif //DA2324_PRJ2_G106_DATAMANAGER_H
