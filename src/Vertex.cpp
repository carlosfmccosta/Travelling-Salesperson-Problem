//
// Created by goncalo on 01-05-2024.
//

#include "Vertex.h"

Vertex::Vertex() : id(0), latitude(0.0), longitude(0.0) {}

Vertex::Vertex(int id, double latitude, double longitude)
        : id(id), latitude(latitude), longitude(longitude) {}

int Vertex::getId() const {
    return id;
}

double Vertex::getLatitude() const {
    return latitude;
}

double Vertex::getLongitude() const {
    return longitude;
}

double Vertex::getDistance() const {
    return dist;
}

void Vertex::setDistance(double distance){
    dist = distance;
}
std::istream& operator>>(std::istream& in, Vertex& vertex) {
    std::string line;
    if (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string token;
        std::getline(iss, token, ','); // Read id
        vertex.id = std::stoi(token);
        std::getline(iss, token, ','); // Read longitude
        vertex.longitude = std::stod(token);
        std::getline(iss, token, ','); // Read latitude
        vertex.latitude = std::stod(token);
    }
    return in;
}

bool Vertex::operator<(Vertex &vertex) const {
    return this->dist < vertex.dist;
}
