//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_EDGE_H
#define DA2324_PRJ2_G106_EDGE_H
#include <fstream>
#include <sstream>

/**
 * @class Edge
 * @brief Represents an edge in a graph.
 */
class Edge {
public:
    int origin; ///< Origin vertex ID of the edge
    int destination; ///< Destination vertex ID of the edge
    double distance; ///< Distance of the edge

public:
    /**
     * @brief Default constructor for Edge class.
     */
    Edge();

    /**
     * @brief Constructor for Edge class.
     * @param origin Origin vertex ID of the edge
     * @param destination Destination vertex ID of the edge
     * @param distance Distance of the edge
     */
    Edge(int origin, int destination, double distance);

    /**
     * @brief Get the origin vertex ID of the edge.
     * @return Origin vertex ID of the edge
     */
    int getOrigin() const;

    /**
     * @brief Get the destination vertex ID of the edge.
     * @return Destination vertex ID of the edge
     */
    int getDestination() const;

    /**
     * @brief Get the distance of the edge.
     * @return Distance of the edge
     */
    double getDistance() const;

    /**
     * @brief Overloaded input stream operator for reading an edge from a stream.
     * @param is Input stream
     * @param edge Edge to read
     * @return Reference to the input stream
     */
    friend std::istream& operator>>(std::istream& is, Edge& edge);

    /**
     * @brief Returns the reverse edge of a given edge.
     *
     * This function takes an edge and returns its reverse edge.
     * The reverse edge is defined as the edge with its source and target vertices swapped.
     *
     * @return The reverse edge of the given edge.
     */
    Edge getReverseEdge() const;
};




#endif //DA2324_PRJ2_G106_EDGE_H
