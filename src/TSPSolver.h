#ifndef DA2324_PRJ2_G106_TSP_SOLVER_H
#define DA2324_PRJ2_G106_TSP_SOLVER_H

#include <cmath>
#include "Graph.h"
#include <algorithm>
#include <random>
#include <memory>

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
     * @param startVert The starting vertex for the algorithm.
     * @return The minimum distance of the TSP solution.
     */
    static double tspBacktracking(const Graph& graph, std::vector<int>& path, const std::string& startVert);

    /**
     * @brief Finds the Minimum Spanning Tree (MST) of a given graph using Prim's algorithm.
     *
     * @param graph The graph for which to find the MST.
     * @param startIndex The starting index for the algorithm.
     * @return Adjacency list representing the MST of the graph.
     */
    std::vector<std::vector<Edge>> prim(Graph& graph, unsigned int startIndex);

    /**
     * @brief Computes a TSP solution using the triangular inequality heuristic.
     *
     * @param graph The graph representing the TSP problem.
     * @param path The resulting path of the TSP solution.
     * @param startVert The starting vertex for the algorithm.
     * @return The total distance of the TSP solution.
     */
    double tspTriangular(Graph& graph, std::vector<int>& path, std::string startVert);

    /**
     * @brief Computes the Haversine distance between two vertices.
     *
     * @param v1 The first vertex.
     * @param v2 The second vertex.
     * @return The distance between the two vertices.
     */
    double haversine(const Vertex& v1, const Vertex& v2);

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
     * @param startVert The starting vertex for the algorithm.
     * @return The total cost of the TSP tour.
     */
    double tspChristofides(Graph& g, std::vector<int>& path, const std::string& startVert);

    double tspNearestNeighbor(const Graph& graph, std::vector<int>& path, const std::string& startVert);

    /**
     * @brief Attempts to solve the Traveling Salesman Problem (TSP) using an adaptation of Christofides algorithm for graphs that aren't necessarily complete.
     *
     * This function attempts to solve the Traveling Salesman Problem (TSP) using an adaptation of the Christofides algorithm. It calculates an
     * approximate solution to the TSP by constructing a Minimum Spanning Tree (MST), finding a minimum weight perfect
     * matching among the odd-degree vertices, and then generating an Eulerian tour with shortcuts. All this is done using only the edges explicitly in the graph.
     *
     * @param g The graph representing the TSP problem.
     * @param path The computed TSP tour path.
     * @param startVert The starting vertex for the algorithm.
     * @return The total cost of the TSP tour. If no tour is found, it returns value -1.
     */
    double tspChristofides_RealWorld(Graph &g, std::vector<int> &path, const std::string &startVert);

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
    static void tspBTRec(const Graph& graph, unsigned int startIndex, unsigned int n, unsigned int count, unsigned int currentPos, double currentValue, double &minValue, std::vector<int>& path, std::vector<int>& currentPath, std::vector<bool>& visited);

    /**
     * @brief Checks if there is a path from the current node to the root node in the graph.
     *
     * @param graph The graph representing the TSP problem.
     * @param currentPos The current position in the graph.
     * @return True if there is a path to the root node, false otherwise.
     */
    static bool hasPathToRoot(const Graph& graph, unsigned int root, unsigned int currentPos);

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
     * @brief Finds the nearest odd-degree neighbor of a given vertex among the specified odd vertices.
     *
     * This function finds the nearest odd-degree neighbor of a given vertex among the specified odd vertices.
     *
     * @param graph The graph representing the TSP problem.
     * @param oddVertices The list of odd-degree vertices.
     * @param origin The origin vertex for which to find the nearest odd neighbor.
     * @return Pointer to the nearest odd neighbor edge.
     */
    std::shared_ptr<Edge> findNearestOddNeighbor(const Graph& graph, const std::vector<int>* oddVertices, const int origin);

    /**
     * @brief Finds the Eulerian tour in the modified graph after adding the shortcuts.
     *
     * This function finds the Eulerian tour in the modified graph after adding the shortcuts to the Minimum Spanning
     * Tree (MST). The Eulerian tour is found using Hierholzer's algorithm.
     *
     * @param eulerianGraph The modified graph with added shortcuts.
     * @param path The resulting Eulerian tour path.
     * @param startIndex The starting index for the algorithm.
     */
    void findEulerianTour(std::vector<std::vector<Edge>>& eulerianGraph, std::vector<int>& path, unsigned int startIndex);

    /**
    * @brief Computes the total cost of a given tour, skipping already visited edges.
    *
    * This function computes the total cost of a given tour represented by a sequence of vertices. It calculates the
    * distance traveled along the tour path, skipping edges that have already been visited.
    *
    * @param path The tour path represented as a sequence of vertex IDs.
    * @param pathFinal The final tour path after skipping already visited edges.
    * @param graph The graph representing the TSP problem.
    * @param startIndex The starting index for the algorithm.
    * @return The total cost of the tour path.
    */
    double computePathCostEuler(const std::vector<int>& path, std::vector<int>& pathFinal, const Graph& graph, unsigned int startIndex);

    /**
     * @brief Finds the Eulerian tour in the modified graph after adding the shortcuts.
     *
     * This function finds the Eulerian tour in the modified graph after adding the shortcuts to the Minimum Spanning
     * Tree (MST). The Eulerian tour is found using an adaptation of Hierholzer's algorithm.
     *
     * @param originalGraph Original graph for which we are trying to solve TSP
     * @param eulerian_graph The modified graph with the added shortcuts
     * @param paths Paths found while building the eulerian path
     * @param startIndex The starting index for the algorithm.
     * @return True if a valid Eulerian tour was found, false otherwise
     */
    bool findEulerianTour_RealWorld(const Graph &originalGraph, std::vector<std::vector<Edge>> &eulerian_graph,
                                    std::vector<std::vector<int>> &paths, unsigned int startIndex);


    /**
     * @brief Finds the Minimum Spanning Tree (MST) of a given graph using Prim's algorithm. Uses only edges explicitly in the graph.
     *
     * @param graph The graph for which to find the MST.
     * @param startIndex The starting index for the algorithm.
     * @return Adjacency list representing the MST of the graph.
     */
    std::vector<std::vector<Edge>> prim_RealWorld(Graph &g, unsigned int startIndex);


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
    std::vector<std::vector<Edge>> findMWPM_RealWorld(Graph &graph, const std::vector<std::vector<Edge>> &mst);

    const Edge *findNearestOddNeighbor_RealWorld(const Graph &graph, const std::vector<int> *odd_vertices, int origin);
};

#endif //DA2324_PRJ2_G106_TSP_SOLVER_H
