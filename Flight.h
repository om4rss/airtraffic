#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>

struct Flight {
    std::string flightId;
    std::string airline;
    std::string origin;
    std::string destination;
    int x;
    int y;
    int altitude;
    int speed;
    int eta;
    int priority;

    Flight() {
        flightId = "";
        airline = "";
        origin = "";
        destination = "";
        x = 0;
        y = 0;
        altitude = 30000;
        speed = 500;
        eta = 60;
        priority = 3;
    }

    Flight(std::string id, std::string air, std::string orig, std::string dest,
           int posX, int posY, int alt, int spd, int estEta, int prio) {
        flightId = id;
        airline = air;
        origin = orig;
        destination = dest;
        x = posX;
        y = posY;
        altitude = alt;
        speed = spd;
        eta = estEta;
        priority = prio;
    }

    bool operator<(const Flight& other) const {
        return flightId < other.flightId;
    }

    bool operator>(const Flight& other) const {
        return flightId > other.flightId;
    }

    bool operator==(const Flight& other) const {
        return flightId == other.flightId;
    }

    bool operator!=(const Flight& other) const {
        return flightId != other.flightId;
    }
};

struct CollisionAlert {
    std::string flightA;
    std::string flightB;
    int verticalDiff;
    std::string fix;

    CollisionAlert() {
        flightA = "";
        flightB = "";
        verticalDiff = 0;
        fix = "";
    }

    CollisionAlert(std::string a, std::string b, int vDiff, std::string rec) {
        flightA = a;
        flightB = b;
        verticalDiff = vDiff;
        fix = rec;
    }
};

#endif
