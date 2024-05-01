#include <gtest/gtest.h>
#include "TSPSolver.h"
#include <iostream>
TEST(TP7_Ex8, testTSP_4x4_symmetric) {
    const unsigned int n = 4;
    const unsigned int dists[n][n] = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};

    auto **ptr = new const unsigned int*[n];
    for (unsigned int i = 0; i < n; i++)
        ptr[i] = dists[i];
    std::vector<int> path;
    Graph graph;
    for (unsigned int i = 0; i < n; ++i) {
        graph.addVertex(Vertex(i, 0, 0));
        for (unsigned int j = 0; j < n; ++j) {
            if (i != j) {
                graph.addEdge(Edge(i, j, dists[i][j]));
            }
        }
    }
    /*
    for(auto x : graph.getVertices()){
        std::cout << "Vertex " << x.getId() << "\n";
    }*/

    /*for(auto i : graph.getEdges()){
        std::cout <<"Edges for vertex " << i.begin()->getOrigin() << ":\n";
        for(auto j : i){
            std::cout <<"Edge to " << j.getDestination() << "\n";
        }
        std::cout << "\n\n";
    }*/

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path), 80);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 3);
    EXPECT_EQ(path[3], 2);
}

TEST(TP7_Ex8, testTSP_4x4_asymmetric) {
    const unsigned int n = 4;
    const unsigned int dists[n][n] = {{0, 10, 15, 20}, {5, 0, 9, 10}, {6, 13, 0, 12}, {8, 8, 9, 0}};

    auto **ptr = new const unsigned int*[n];
    for (unsigned int i = 0; i < n; i++)
        ptr[i] = dists[i];
    std::vector<int> path;
    Graph graph;
    for (unsigned int i = 0; i < n; ++i) {
        graph.addVertex(Vertex(i, 0, 0));
        for (unsigned int j = 0; j < n; ++j) {
            if (i != j) {
                graph.addEdge(Edge(i, j, dists[i][j]));
            }
        }
    }

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path), 35);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 3);
    EXPECT_EQ(path[3], 2);
}

TEST(TP7_Ex8, testTSP_5x5_symmetric) {
    const unsigned int n = 5;
    const unsigned int dists[n][n] = {{0,12,10,19,8},{12,0,3,7,2},{10,3,0,6,20},{19,7,6,0,4},{8,2,20,4,0}};

    // Convert 2D array to double pointer
    auto **ptr = new const unsigned int*[n];
    for (unsigned int i = 0; i < n; i++)
        ptr[i] = dists[i];
    std::vector<int> path;
    Graph graph;
    for (unsigned int i = 0; i < n; ++i) {
        graph.addVertex(Vertex(i, 0, 0));
        for (unsigned int j = 0; j < n; ++j) {
            if (i != j) {
                graph.addEdge(Edge(i, j, dists[i][j]));
            }
        }
    }

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path), 32);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 2);
    EXPECT_EQ(path[2], 1);
    EXPECT_EQ(path[3], 3);
    EXPECT_EQ(path[4], 4);
}
