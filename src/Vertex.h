//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_VERTEX_H
#define DA2324_PRJ2_G106_VERTEX_H

#include <fstream>
#include <sstream>
#include <memory>
#include "MutablePriorityQueue.h"
#include "Edge.h"

/**
 * @class Vertex
 * @brief Represents a vertex in a graph.
 */
class Vertex {
protected:
    int id; ///< ID of the vertex
    double latitude; ///< Latitude of the vertex
    double longitude; ///< Longitude of the vertex

    int queueIndex = 0; ///< Index of the vertex in the MutablePriorityQueue
    bool visited = false; ///< Bool that indicates whether a vertex has been visited or not
    double dist = 0.0; ///< The distance of a vertex
    std::shared_ptr<Edge> path = nullptr;

public:

    /**
     * @brief Default constructor for Vertex class.
     * Initializes the vertex with default values (id = 0, latitude = 0.0, longitude = 0.0).
     */
    Vertex();

    /**
     * @brief Constructor for Vertex class.
     * @param id ID of the vertex
     * @param latitude Latitude of the vertex
     * @param longitude Longitude of the vertex
     */
    Vertex(int id, double latitude, double longitude);

    /**
     * @brief Get the ID of the vertex.
     * @return ID of the vertex
     */
    int getId() const;

    /**
     * @brief Get the latitude of the vertex.
     * @return Latitude of the vertex
     */
    double getLatitude() const;

    /**
     * @brief Get the longitude of the vertex.
     * @return Longitude of the vertex
     */
    double getLongitude() const;

    /**
     * @brief Get the distance of the vertex.
     * @return Distance of the vertex
     */
    double getDistance() const;

    /**
     * @brief Sets the distance of the vertex.
     * @param distance The new distance value for the vertex.
     */
    void setDistance(double distance);

    /**
     * @brief Overload the input stream operator to read vertex data from a file.
     * @param in Input stream
     * @param vertex Vertex object to populate
     * @return Reference to the input stream
     */
    friend std::istream& operator>>(std::istream& in, Vertex& vertex);

    /**
     * @brief Less-than comparison operator for vertices.
     *
     * @param vertex The vertex to compare against.
     * @return true if this vertex is less than the given vertex, false otherwise.
     */
    bool operator<(Vertex &vertex) const;

    friend class MutablePriorityQueue<Vertex>;
    friend class Graph;
    friend class TSPSolver;
};


#endif //DA2324_PRJ2_G106_VERTEX_H
