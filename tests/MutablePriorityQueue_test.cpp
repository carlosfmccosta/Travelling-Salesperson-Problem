#include "gtest/gtest.h"
#include "MutablePriorityQueue.h"
#include "Vertex.h"

// Test case for inserting elements into the priority queue
TEST(MutablePriorityQueueTest, InsertTest) {
    MutablePriorityQueue<Vertex> priorityQueue;

    Vertex v1(1, 0.0, 0.0);
    Vertex v2(2, 1.0, 1.0);
    Vertex v3(3, 2.0, 2.0);

    priorityQueue.insert(&v1);
    priorityQueue.insert(&v2);
    priorityQueue.insert(&v3);

    EXPECT_FALSE(priorityQueue.empty());
}

// Test case for extracting the minimum element from the priority queue
TEST(MutablePriorityQueueTest, ExtractMinTest) {
    MutablePriorityQueue<Vertex> priorityQueue;

    Vertex v1(1, 0.0, 0.0);
    Vertex v2(2, 1.0, 1.0);
    Vertex v3(3, 2.0, 3.0);

    v1.setDistance(40);
    v2.setDistance(10);
    v3.setDistance(5);

    priorityQueue.insert(&v1);
    priorityQueue.insert(&v2);
    priorityQueue.insert(&v3);

    Vertex *minVertex = priorityQueue.extractMin();

    EXPECT_EQ(minVertex->getId(), 3);
    EXPECT_EQ(minVertex->getLatitude(), 2.0);
    EXPECT_EQ(minVertex->getLongitude(), 3.0);

}

// Test case for decreasing the key of an element in the priority queue
TEST(MutablePriorityQueueTest, DecreaseKeyTest) {
    MutablePriorityQueue<Vertex> priorityQueue;

    Vertex v1(1, 0.0, 0.0);
    Vertex v2(2, 1.0, 1.0);
    Vertex v3(3, 2.0, 2.0);
    v1.setDistance(1);
    v2.setDistance(2);
    v3.setDistance(3);

    priorityQueue.insert(&v1);
    priorityQueue.insert(&v2);
    priorityQueue.insert(&v3);

    v2.setDistance(0.5);
    priorityQueue.decreaseKey(&v2);

    Vertex *minVertex = priorityQueue.extractMin();

    EXPECT_EQ(minVertex->getId(), 2);
    EXPECT_EQ(minVertex->getLatitude(), 1.0);
    EXPECT_EQ(minVertex->getLongitude(), 1.0);

}

TEST(MutablePriorityQueueTest, EmptyTest) {
    MutablePriorityQueue<Vertex> priorityQueue;

    EXPECT_TRUE(priorityQueue.empty());

    Vertex v1(1, 0.0, 0.0);
    priorityQueue.insert(&v1);

    EXPECT_FALSE(priorityQueue.empty());
}
