//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_TSP_SOLVER_H
#define DA2324_PRJ2_G106_TSP_SOLVER_H


#include "Graph.h"

class TSPSolver {
public:
    /**
     * @brief Solves the Traveling Salesperson Problem (TSP) using backtracking algorithm.
     *
     * @param graph The graph representing the TSP problem
     * @param path The resulting path of the TSP solution
     * @return The minimum distance of the TSP solution
     */
    static unsigned int tspBacktracking(const Graph& graph, std::vector<int>& path);

private:
    /**
     * @brief Recursive function for solving the TSP using backtracking algorithm.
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
    static void tspBTRec(const Graph& graph, unsigned int n, unsigned int count, unsigned int currentPos, unsigned int currentValue, unsigned int &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited);

    /**
     * @brief Checks if there is a path from the current node to the root node in the graph.
     *
     * @param graph The graph representing the TSP problem.
     * @param currentPos The current position in the graph.
     * @return True if there is a path to the root node, false otherwise.
     */
    static bool hasPathToRoot(const Graph& graph, unsigned int currentPos);

};


#endif //DA2324_PRJ2_G106_TSP_SOLVER_H
