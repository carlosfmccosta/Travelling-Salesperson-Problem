#include <gtest/gtest.h>
#include "Graph.h"
#include "DataManager.h"

TEST(GraphTest, AddVerticesAndEdges) {
    Graph graph;

    graph.addVertex(Vertex(0, 0.0, 0.0));
    graph.addVertex(Vertex(1, 1.0, 1.0));
    graph.addVertex(Vertex(2, 2.0, 2.0));

    graph.addEdge(Edge(0, 1, 10.0));
    graph.addEdge(Edge(1, 2, 20.0));

    EXPECT_EQ(graph.numVertices(), 3);

    EXPECT_EQ(graph.numEdges(), 4);
}

TEST(GraphTest, GetVertices) {
    Graph graph;

    graph.addVertex(Vertex(0, 0.0, 0.0));
    graph.addVertex(Vertex(1, 1.0, 1.0));
    graph.addVertex(Vertex(2, 2.0, 2.0));

    const auto& vertices = graph.getVertices();

    EXPECT_EQ(vertices->size(), 3);
    EXPECT_EQ(vertices->at(0).getId(), 0);
    EXPECT_EQ(vertices->at(1).getId(), 1);
    EXPECT_EQ(vertices->at(2).getId(), 2);
}

TEST(GraphTest, GetEdges) {
    Graph graph;

    graph.addVertex(Vertex(0, 0.0, 0.0));
    graph.addVertex(Vertex(1, 1.0, 1.0));
    graph.addVertex(Vertex(2, 2.0, 2.0));

    graph.addEdge(Edge(0, 1, 10.0));
    graph.addEdge(Edge(1, 2, 20.0));

    const auto& edges = graph.getEdges();

    EXPECT_EQ(edges->size(), 3);
    EXPECT_EQ(edges->at(0).size(), 1);
    EXPECT_EQ(edges->at(1).size(), 2);
    EXPECT_EQ(edges->at(2).size(), 1);
}


TEST(GraphTest, DistanceCalculation) {
    Graph graph;
    Vertex v1(0, 0.0, 0.0);
    Vertex v2(1, 1.0, 1.0);
    double expectedDistance = 157250.0;
    double computedDistance = graph.computeDistance(v1, v2);
    double tolerance = 1;
    ASSERT_NEAR(computedDistance, expectedDistance, tolerance);
}