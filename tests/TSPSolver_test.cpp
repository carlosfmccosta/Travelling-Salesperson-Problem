#include <gtest/gtest.h>
#include "TSPSolver.h"
#include <iostream>

class TSPSolverTestClass : public ::testing::Test {
protected:
    TSPSolver tspSolver;
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(TSPSolverTestClass, testTSP_4x4_symmetric) {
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

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path, "0"), 80);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 3);
    EXPECT_EQ(path[3], 2);
}

TEST_F(TSPSolverTestClass, testTSP_5x5_symmetric) {
    const unsigned int n = 5;
    const unsigned int dists[n][n] = {{0,12,10,19,8},{12,0,3,7,2},{10,3,0,6,20},{19,7,6,0,4},{8,2,20,4,0}};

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

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path, "0"), 32);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 2);
    EXPECT_EQ(path[2], 1);
    EXPECT_EQ(path[3], 3);
    EXPECT_EQ(path[4], 4);
}

TEST_F(TSPSolverTestClass, TspBacktrackingTest) {
    Graph graph;

    graph.addEdge(Edge(0, 1, 10));
    graph.addEdge(Edge(0, 2, 15));
    graph.addEdge(Edge(1, 2, 20));

    graph.addVertex(Vertex(0, 0, 0));
    graph.addVertex(Vertex(1, 0, 0));
    graph.addVertex(Vertex(2, 0, 0));

    std::vector<int> path;
    double minValue = TSPSolver::tspBacktracking(graph, path, "0");

    EXPECT_EQ(minValue, 45);

    EXPECT_EQ(path.size(), 3);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 2);
}

TEST_F(TSPSolverTestClass, TspBacktrackingTest2) {
    Graph graph;

    graph.addEdge(Edge(0, 1, 2));
    graph.addEdge(Edge(0, 2, 20));
    graph.addEdge(Edge(0, 3, 4));
    graph.addEdge(Edge(0, 4, 8));

    graph.addEdge(Edge(1, 2, 3));
    graph.addEdge(Edge(1, 3, 7));
    graph.addEdge(Edge(1, 4, 12));

    graph.addEdge(Edge(2, 3, 6));
    graph.addEdge(Edge(2, 4, 10));

    graph.addEdge(Edge(3, 4, 19));

    graph.addVertex(Vertex(0, 0, 0));
    graph.addVertex(Vertex(1, 0, 0));
    graph.addVertex(Vertex(2, 0, 0));
    graph.addVertex(Vertex(3, 0, 0));
    graph.addVertex(Vertex(4, 0, 0));


    std::vector<int> path;
    double minValue = TSPSolver::tspBacktracking(graph, path, "0");

    EXPECT_EQ(minValue, 32);

    EXPECT_EQ(path.size(), 5);
    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 3);
    EXPECT_EQ(path[2], 1);
    EXPECT_EQ(path[3], 2);
    EXPECT_EQ(path[4], 4);
}
TEST_F(TSPSolverTestClass, BasicTest) {
    Graph graph;

    graph.addVertex(Vertex(0, 0.0, 0.0));
    graph.addVertex(Vertex(1, 1.0, 1.0));
    graph.addVertex(Vertex(2, 2.0, 2.0));
    graph.addVertex(Vertex(3, 3.0, 3.0));

    graph.addEdge(Edge(0, 1, 10.0)); // Edge from vertex 0 to vertex 1 with distance 10.0
    graph.addEdge(Edge(1, 2, 15.0)); // Edge from vertex 1 to vertex 2 with distance 15.0
    graph.addEdge(Edge(2, 3, 20.0)); // Edge from vertex 2 to vertex 3 with distance 20.0

    std::vector<std::vector<Edge>> mstEdges = tspSolver.prim(graph, 0);

    ASSERT_EQ(mstEdges.size(), graph.getVertices()->size());

    ASSERT_EQ(mstEdges[0].size(), 1);
    ASSERT_EQ(mstEdges[1].size(), 2);
    ASSERT_EQ(mstEdges[2].size(), 2);
    ASSERT_EQ(mstEdges[3].size(), 1);

    for (size_t i = 0; i < mstEdges.size(); ++i) {
        for (const Edge& edge : mstEdges[i]) {
            ASSERT_EQ(edge.getOrigin(), i);
            ASSERT_EQ(edge.getDestination(), edge.getReverseEdge().getOrigin());
        }
    }
}

TEST_F(TSPSolverTestClass, DistanceCalculation) {
    TSPSolver tspSolver;
    Vertex v1(0, 0.0, 0.0);
    Vertex v2(1, 1.0, 1.0);
    double expectedDistance = 157250.0;
    double computedDistance = tspSolver.computeDistance(v1, v2);
    double tolerance = 1;
    ASSERT_NEAR(computedDistance, expectedDistance, tolerance);
}

// Test case for computePathCost function
TEST_F(TSPSolverTestClass, CostCalculation) {
    Graph graph;

    graph.addEdge(Edge(0, 1, 10));
    graph.addEdge(Edge(1, 2, 20));
    graph.addEdge(Edge(2, 3, 30));
    graph.addEdge(Edge(3, 0, 40));

    graph.addVertex(Vertex(0, 0, 0));
    graph.addVertex(Vertex(1, 0, 0));
    graph.addVertex(Vertex(2, 0, 0));
    graph.addVertex(Vertex(3, 0, 0));

    std::vector<int> path = {0, 1, 2, 3, 0};

    double expectedCost = 100.0;

    double computedCost = tspSolver.computePathCost(path, graph);

    EXPECT_DOUBLE_EQ(computedCost, expectedCost);
}

// Test case for computePathCost function that needs computing Haversine for one edge
TEST_F(TSPSolverTestClass, CostCalculationUsingHaversine) {
    Graph graph;

    graph.addEdge(Edge(0, 1, 10));
    graph.addEdge(Edge(1, 2, 20));
    graph.addEdge(Edge(2, 3, 30));

    Vertex v0 = Vertex(0, 0, 0);
    Vertex v1 = Vertex(1, 0, 0);
    Vertex v2 = Vertex(2, 0, 0);
    Vertex v3 = Vertex(3, 2, 2);

    graph.addVertex(v0);
    graph.addVertex(v1);
    graph.addVertex(v2);
    graph.addVertex(v3);

    std::vector<int> path = {0, 1, 2, 3, 0};

    double expectedCost = 60 + tspSolver.computeDistance(v0, v3);

    double computedCost = tspSolver.computePathCost(path, graph);

    EXPECT_DOUBLE_EQ(computedCost, expectedCost);
}


TEST_F(TSPSolverTestClass, findMWPMTest) {
    Graph graph;

    graph.addVertex(Vertex(0, 0.0, 0.0));
    graph.addVertex(Vertex(1, 0.0, 0.0));
    graph.addVertex(Vertex(2, 0.0, 0.0));
    graph.addVertex(Vertex(3, 0.0, 0.0));

    Edge a(0, 1, 2.0);
    Edge b(0, 2, 3.0);
    Edge c(0, 3, 4.0);
    Edge d(2, 3, 3.0);
    Edge e(1, 2, 1.0);
    graph.addEdge(a);
    graph.addEdge(b);
    graph.addEdge(c);
    graph.addEdge(d);
    graph.addEdge(e);

    std::vector<std::vector<Edge>> mst(4);
    mst[0].push_back(a);
    mst[1].push_back(a.getReverseEdge());
    mst[1].push_back(e);
    mst[2].push_back(e.getReverseEdge());
    mst[2].push_back(d);
    mst[3].push_back(d.getReverseEdge());

    std::vector<std::vector<Edge>> mwpm = tspSolver.findMWPM(graph, mst);

    ASSERT_EQ(mwpm[0].size(), 1);
    ASSERT_EQ(mwpm[0][0].destination, 3);
    ASSERT_EQ(mwpm[0][0].distance, 4);

    ASSERT_EQ(mwpm[1].size(), 0);

    ASSERT_EQ(mwpm[2].size(), 0);

    ASSERT_EQ(mwpm[3].size(), 1);
    ASSERT_EQ(mwpm[3][0].destination, 0);
    ASSERT_EQ(mwpm[3][0].distance, 4);
}

TEST_F(TSPSolverTestClass, testTSP_4x4_symmetric_withStartVertex1) {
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

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path, "1"), 80);
    EXPECT_EQ(path[0], 1);
    EXPECT_EQ(path[1], 0);
    EXPECT_EQ(path[2], 2);
    EXPECT_EQ(path[3], 3);
}

TEST_F(TSPSolverTestClass, testTSP_5x5_symmetric_withStartVertex3) {
    const unsigned int n = 5;
    const unsigned int dists[n][n] = {{0,12,10,19,8},{12,0,3,7,2},{10,3,0,6,20},{19,7,6,0,4},{8,2,20,4,0}};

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

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path, "3"), 32);
    EXPECT_EQ(path[0], 3);
    EXPECT_EQ(path[1], 1);
    EXPECT_EQ(path[2], 2);
    EXPECT_EQ(path[3], 0);
    EXPECT_EQ(path[4], 4);
}

TEST_F(TSPSolverTestClass, testTSP_StartVertexOutOfRange) {
    const unsigned int n = 5;
    const unsigned int dists[n][n] = {{0,12,10,19,8},{12,0,3,7,2},{10,3,0,6,20},{19,7,6,0,4},{8,2,20,4,0}};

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

    int startVertex = n + 1;

    EXPECT_EQ(TSPSolver::tspBacktracking(graph, path, std::to_string(startVertex)), -1);
}
