//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_TSP_SOLVER_H
#define DA2324_PRJ2_G106_TSP_SOLVER_H


#include <cmath>
#include "Graph.h"
#include <algorithm>
#include <random>


/**
 * @brief Class for solving the Traveling Salesperson Problem (TSP).
 */
class TSPSolver {
public:
    /**
     * @brief Solves the Traveling Salesperson Problem (TSP) using the backtracking algorithm.
     *
     * @param graph The graph representing the TSP problem.
     * @param path The resulting path of the TSP solution.
     * @return The minimum distance of the TSP solution.
     */
    static double tspBacktracking(const Graph& graph, std::vector<int>& path,std::string startVert);

    /**
     * @brief Finds the Minimum Spanning Tree (MST) of a given graph using Prim's algorithm.
     *
     * @param graph The graph for which to find the MST.
     * @return Adjacency list representing the MST of the graph.
     */
    std::vector<std::vector<Edge>> prim(Graph& graph);

    /**
     * @brief Computes a TSP solution using the triangular inequality heuristic.
     *
     * @param graph The graph representing the TSP problem.
     * @param path The resulting path of the TSP solution.
     * @return The total distance of the TSP solution.
     */
    double tspTriangular(Graph& graph, std::vector<int>& path,std::string startVert);

    /**
     * @brief Computes the Haversine distance between two vertices.
     *
     * @param v1 The first vertex.
     * @param v2 The second vertex.
     * @return The distance between the two vertices.
     */
    double computeDistance(const Vertex& v1, const Vertex& v2);

    /**
     * @brief Computes the total cost of a given tour.
     *
     * @param path The tour represented as a vector of vertex IDs.
     * @param graph The graph representing the TSP problem.
     * @return The total cost of the tour.
     */
    double computePathCost(const std::vector<int>& path, const Graph& graph);

    /**
    * @brief Finds the Minimum Weight Perfect Matching (MWPM) among the odd-degree vertices of the given MST.
    *
    * This function finds the Minimum Weight Perfect Matching (MWPM) among the odd-degree vertices of the given Minimum
    * Spanning Tree (MST). The MWPM is calculated using the blossom algorithm.
    *
    * @param graph The graph representing the TSP problem.
    * @param mst The Minimum Spanning Tree (MST) represented as an adjacency list.
    * @return The minimum weight perfect matching among the odd-degree vertices.
    */
    std::vector<std::vector<Edge>> findMWPM(Graph& graph, const std::vector<std::vector<Edge>>& mst);


    /**
     * @brief Solves the Traveling Salesman Problem (TSP) using the Christofides algorithm.
     *
     * This function solves the Traveling Salesman Problem (TSP) using the Christofides algorithm. It calculates an
     * approximate solution to the TSP by constructing a Minimum Spanning Tree (MST), finding a minimum weight perfect
     * matching among the odd-degree vertices, and then generating an Eulerian tour with shortcuts.
     *
     * @param g The graph representing the TSP problem.
     * @param path The computed TSP tour path.
     * @return The total cost of the TSP tour.
     */
    double tspChristofides(Graph& g, std::vector<int>& path,std::string startVert);

private:
    /**
     * @brief Recursive function for solving the TSP using the backtracking algorithm.
     *
     * This function recursively explores all possible paths in the graph to find the optimal solution
     * for the Traveling Salesman Problem (TSP).
     *
     * @param graph The graph representing the TSP problem.
     * @param n The number of vertices in the graph.
     * @param count The current count of visited vertices.
     * @param currentPos The current position in the graph.
     * @param currentValue The current accumulated distance of the path.
     * @param minValue Reference to the minimum distance found so far.
     * @param path Reference to the optimal path found.
     * @param currentPath The current path being explored.
     * @param visited Vector indicating which vertices have been visited.
     */
    static void tspBTRec(const Graph& graph, unsigned int n, unsigned int count, unsigned int currentPos, double currentValue, double &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited);

    /**
     * @brief Checks if there is a path from the current node to the root node in the graph.
     *
     * @param graph The graph representing the TSP problem.
     * @param currentPos The current position in the graph.
     * @return True if there is a path to the root node, false otherwise.
     */
    static bool hasPathToRoot(const Graph& graph, unsigned int currentPos);

    /**
     * @brief Converts degrees to radians.
     *
     * This function converts an angle given in degrees to radians.
     *
     * @param coord The angle in degrees.
     * @return The angle in radians.
     */
    double convertToRadians(double coord);

    /**
     * @brief Performs a preorder walk traversal starting from a given vertex using the MST edges.
     *
     * @param mst The minimum spanning tree represented as an adjacency list.
     * @param currentVertex The current vertex being visited.
     * @param visited Vector indicating which vertices have been visited.
     * @param tour Vector containing the preorder walk tour.
     */
    void preorderWalkRec(const std::vector<std::vector<Edge>>& mst, int currentVertex, std::vector<bool>& visited, std::vector<int>& tour);

    /**
     * @brief Finds the Minimum Weight Perfect Matching (MWPM) among the odd-degree vertices of the given MST.
     *
     * @param mst The Minimum Spanning Tree (MST) represented as an adjacency list.
     * @return The minimum weight perfect matching among the odd-degree vertices.
     */


    const Edge* findNearestOddNeighbor(const Graph& graph, const std::vector<int>* odd_vertices,  const int origin);

    /**
    * @brief Computes the total cost of a given tour, skipping already visited edges.
    *
    * This function computes the total cost of a given tour represented by a sequence of vertices. It calculates the
    * distance traveled along the tour path, skipping edges that have already been visited.
    *
    * @param path The tour path represented as a sequence of vertex IDs.
    * @param path_final The final tour path after skipping already visited edges.
    * @param graph The graph representing the TSP problem.
    * @return The total cost of the tour path.
    */
    double computePathCostEuler(const std::vector<int>& path, std::vector<int>& path_final, const Graph& graph);


};


#endif //DA2324_PRJ2_G106_TSP_SOLVER_H
