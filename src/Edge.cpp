//
// Created by goncalo on 01-05-2024.
//

#include <iostream>
#include "Edge.h"

Edge::Edge()
        : origin(0), destination(0), distance(0.0) {}

Edge::Edge(int origin, int destination, double distance)
        : origin(origin), destination(destination), distance(distance) {}

int Edge::getOrigin() const {
    return origin;
}

int Edge::getDestination() const {
    return destination;
}

double Edge::getDistance() const {
    return distance;
}

std::istream& operator>>(std::istream& is, Edge& edge) {
    char comma;
    is >> edge.origin >> comma >> edge.destination >> comma >> edge.distance;
    return is;
}

Edge Edge::getReverseEdge() const{
    Edge result(destination, origin, distance);
    return result;
}
