#include <gtest/gtest.h>
#include "Graph.h"
#include "DataManager.h"


std::string createTempFile(const std::string& content) {
    std::string filename = "temp";
    filename+= "_" + content + ".txt";
    std::ofstream file(filename);
    file << content;
    file.close();
    return filename;
}

// Test case for populating graph from files
TEST(DataManagerTest, PopulateFromFile) {
    DataManager dataManager;
    std::string edgeData = "0,1,10.0\n"
                           "0,2,20.0\n"
                           "1,2,30.0\n";
    std::string vertexData = "0,0.0,0.0\n"
                             "1,1.0,1.0\n"
                             "2,2.0,2.0\n";
    std::string edgeFilename = createTempFile(edgeData);
    std::string vertexFilename = createTempFile(vertexData);

    Graph graph;
    dataManager.populateFromFiles(&graph, edgeFilename, vertexFilename);

    ASSERT_EQ(graph.getEdges()->size(), 3);
    ASSERT_EQ(graph.getVertices()->size(), 3);

    EXPECT_EQ(graph.getEdges()->at(0).size(), 2);
    EXPECT_EQ(graph.getEdges()->at(1).size(), 2);
    EXPECT_EQ(graph.getEdges()->at(2).size(), 2);

    EXPECT_EQ(graph.getVertices()->at(0).getId(), 0);
    EXPECT_EQ(graph.getVertices()->at(1).getId(), 1);
    EXPECT_EQ(graph.getVertices()->at(2).getId(), 2);

    std::remove(edgeFilename.c_str());
    std::remove(vertexFilename.c_str());
}

// Test case for populating graph from edge file only
TEST(DataManagerTest, PopulateFromEdgeFileOnly) {
    DataManager dataManager;
    std::string edgeData = "0,1,10.5\n"
                           "1,2,20.3\n"
                           "2,3,30.2\n"
                           "3,0,40.1\n"
                           "1,3,15.7\n"
                           "0,2,25.9\n"
                           "2,1,18.6\n";
    std::string edgeFilename = createTempFile(edgeData);

    Graph graph;
    dataManager.populateFromFiles(&graph, edgeFilename);

    ASSERT_EQ(graph.getEdges()->size(), 4);
    ASSERT_EQ(graph.getVertices()->size(), 4);

    const auto& edges = graph.getEdges();
    EXPECT_EQ(edges->at(0).size(), 3);
    EXPECT_EQ(edges->at(1).size(), 4);
    EXPECT_EQ(edges->at(2).size(), 4);
    EXPECT_EQ(edges->at(3).size(), 3);

    std::remove(edgeFilename.c_str());
}
