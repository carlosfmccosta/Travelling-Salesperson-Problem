//
// Created by goncalo on 01-05-2024.
//

#ifndef DA2324_PRJ2_G106_VERTEX_H
#define DA2324_PRJ2_G106_VERTEX_H

#include <fstream>
#include <sstream>
/**
 * @class Vertex
 * @brief Represents a vertex in a graph.
 */
class Vertex {
private:
    int id; ///< ID of the vertex
    double latitude; ///< Latitude of the vertex
    double longitude; ///< Longitude of the vertex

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
     * @brief Overload the input stream operator to read vertex data from a file.
     * @param in Input stream
     * @param vertex Vertex object to populate
     * @return Reference to the input stream
     */
    friend std::istream& operator>>(std::istream& in, Vertex& vertex);
};


#endif //DA2324_PRJ2_G106_VERTEX_H
