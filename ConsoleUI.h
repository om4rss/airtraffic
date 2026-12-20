#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <iomanip>
#include <iostream>
#include <string>
#include "AirspaceSystem.h"

class ConsoleUI {
// --- Hagar's part: console menu, input validation, sorted table, and handlers ---
private:
    AirspaceSystem& system;

    void clearInput() const {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    int readInt(const std::string& prompt, int minVal, int maxVal) const {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= minVal && value <= maxVal) {
                clearInput();
                return value;
            }
            std::cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
            clearInput();
        }
    }

    std::string priorityLabel(int p) const {
        if (p == 1) return "EMERGENCY";
        if (p == 2) return "HIGH";
        return "NORMAL";
    }

public:
    ConsoleUI(AirspaceSystem& sys) : system(sys) {}

    void printHeader() const {
        std::cout << "\n============================================================\n";
        std::cout << "           STRATOS - AIR TRAFFIC CONTROL SYSTEM             \n";
        std::cout << "============================================================\n";
        std::cout << " Active Flights: " << system.getFlightCount()
                  << " | Active Alerts: " << system.getAlerts().getSize() << "\n";
        std::cout << "------------------------------------------------------------\n";
    }

    void printMenu() const {
        std::cout << "  1. View Airspace Radar (20x20 Grid)\n";
        std::cout << "  2. Display All Flights (Sorted by Attribute)\n";
        std::cout << "  3. Add New Flight\n";
        std::cout << "  4. Search Flight by ID\n";
        std::cout << "  5. Remove Flight\n";
        std::cout << "  6. Update Flight Altitude\n";
        std::cout << "  7. View & Auto-Resolve Collision Alerts\n";
        std::cout << "  8. Process Next Landing (Priority Queue)\n";
        std::cout << "  0. Exit\n";
        std::cout << "------------------------------------------------------------\n";
    }

    void displayFlightsTable(int sortOption) {
        LinkedList<Flight> flights;
        system.getSortedFlights(sortOption, flights);
        if (flights.isEmpty()) {
            std::cout << "\nNo flights currently in airspace.\n";
            return;
        }

        std::cout << "\n"
                  << std::left
                  << std::setw(9) << "ID"
                  << std::setw(12) << "Airline"
                  << std::setw(10) << "Route"
                  << std::setw(10) << "Pos(X,Y)"
                  << std::setw(10) << "Alt(ft)"
                  << std::setw(8) << "Spd"
                  << std::setw(7) << "ETA"
                  << std::setw(10) << "Priority" << "\n";
        std::cout << std::string(76, '-') << "\n";

        for (int i = 0; i < flights.getSize(); i++) {
            Flight f = flights.get(i);
            std::string route = f.origin + "->" + f.destination;
            std::string pos = std::to_string(f.x) + "," + std::to_string(f.y);
            std::cout << std::left
                      << std::setw(9) << f.flightId
                      << std::setw(12) << f.airline
                      << std::setw(10) << route
                      << std::setw(10) << pos
                      << std::setw(10) << f.altitude
                      << std::setw(8) << f.speed
                      << std::setw(7) << f.eta
                      << std::setw(10) << priorityLabel(f.priority);
            if (system.isFlightInAlert(f.flightId)) {
                std::cout << " [!]";
            }
            std::cout << "\n";
        }
    }

    // --- Mariem's part: 20x20 ASCII radar ---
    void displayRadar() {
        const int GRID = 20;
        std::string grid[GRID][GRID];
        for (int r = 0; r < GRID; r++) {
            for (int c = 0; c < GRID; c++) {
                grid[r][c] = " . ";
            }
        }

        LinkedList<Flight> flights;
        system.getSortedFlights(SORT_BY_ID, flights);
        for (int i = 0; i < flights.getSize(); i++) {
            Flight f = flights.get(i);
            int col = f.x;
            int row = f.y;
            if (col >= 0 && col < GRID && row >= 0 && row < GRID) {
                if (system.isFlightInAlert(f.flightId)) {
                    grid[row][col] = "[!]";
                } else if (grid[row][col] != "[!]") {
                    std::string tag = f.flightId.substr(0, 2);
                    while (tag.length() < 2) {
                        tag += " ";
                    }
                    grid[row][col] = " " + tag;
                }
            }
        }

        std::cout << "\n--- AIRSPACE RADAR (20x20 Sector | [!] = Collision Risk) ---\n";
        for (int r = GRID - 1; r >= 0; r--) {
            std::cout << std::setw(2) << r << "|";
            for (int c = 0; c < GRID; c++) {
                std::cout << grid[r][c];
            }
            std::cout << "\n";
        }
        std::cout << "  +" << std::string(GRID * 3, '-') << "\n";
    }

    // --- Hagar's part: menu handlers and main loop ---
    void handleAddFlight() {
        std::string id, airline, origin, dest;
        std::cout << "Flight ID (e.g. EGY505): ";
        std::cin >> id;
        std::cout << "Airline (no spaces): ";
        std::cin >> airline;
        std::cout << "Origin (3-letter code): ";
        std::cin >> origin;
        std::cout << "Destination (3-letter code): ";
        std::cin >> dest;
        clearInput();

        int x = readInt("X coordinate (0-19): ", 0, 19);
        int y = readInt("Y coordinate (0-19): ", 0, 19);
        int alt = readInt("Altitude in feet (1000-45000): ", 1000, 45000);
        int spd = readInt("Speed in knots (150-650): ", 150, 650);
        int eta = readInt("ETA in minutes (1-300): ", 1, 300);
        int prio = readInt("Priority (1=Emergency, 2=High, 3=Normal): ", 1, 3);

        Flight f(id, airline, origin, dest, x, y, alt, spd, eta, prio);
        if (system.addFlight(f)) {
            std::cout << "Flight " << id << " added successfully.\n";
        } else {
            std::cout << "Flight " << id << " already exists or is invalid.\n";
        }
    }

    void handleSearchFlight() {
        std::string id;
        std::cout << "Enter Flight ID to search: ";
        std::cin >> id;
        clearInput();
        Flight* f = system.searchFlight(id);
        if (f == nullptr) {
            std::cout << "Flight " << id << " not found.\n";
        } else {
            std::cout << "\nFound: " << f->flightId << " (" << f->airline << ") "
                      << f->origin << " -> " << f->destination
                      << " | Pos: (" << f->x << ", " << f->y << ")"
                      << " | Alt: " << f->altitude << " ft"
                      << " | Speed: " << f->speed << " kts"
                      << " | ETA: " << f->eta << " min"
                      << " | Priority: " << priorityLabel(f->priority) << "\n";
        }
    }

    void handleRemoveFlight() {
        std::string id;
        std::cout << "Enter Flight ID to remove: ";
        std::cin >> id;
        clearInput();
        if (system.removeFlight(id)) {
            std::cout << "Flight " << id << " removed.\n";
        } else {
            std::cout << "Flight " << id << " not found.\n";
        }
    }

    void handleUpdateAltitude() {
        std::string id;
        std::cout << "Enter Flight ID: ";
        std::cin >> id;
        clearInput();
        int alt = readInt("New altitude (1000-45000 ft): ", 1000, 45000);
        if (system.updateAltitude(id, alt)) {
            std::cout << "Altitude updated for " << id << ".\n";
        } else {
            std::cout << "Flight " << id << " not found.\n";
        }
    }

    void handleAlerts() {
        LinkedList<CollisionAlert>& alerts = system.getAlerts();
        if (alerts.isEmpty()) {
            std::cout << "\nAll clear. No collision risks detected.\n";
            return;
        }
        std::cout << "\n--- ACTIVE COLLISION ALERTS ---\n";
        for (int i = 0; i < alerts.getSize(); i++) {
            CollisionAlert a = alerts.get(i);
            std::cout << " [!] " << a.flightA << " <-> " << a.flightB
                      << " | Vertical Diff: " << a.verticalDiff << " ft"
                      << " | Fix: " << a.fix << "\n";
        }
        int choice = readInt("\nAuto-resolve all conflicts now? (1=Yes, 0=No): ", 0, 1);
        if (choice == 1) {
            int count = system.resolveConflicts();
            std::cout << "Resolved " << count << " conflict(s).\n";
        }
    }

    void handleNextLanding() {
        Flight f;
        if (system.processNextLanding(f)) {
            std::cout << "Cleared for landing: " << f.flightId
                      << " (" << f.airline << ", Priority: " << priorityLabel(f.priority)
                      << ", ETA: " << f.eta << " min).\n";
        } else {
            std::cout << "No flights in landing queue.\n";
        }
    }

    void run() {
        while (true) {
            printHeader();
            printMenu();
            int choice = readInt("Select option: ", 0, 8);

            if (choice == 0) {
                std::cout << "Exiting Stratos.\n";
                break;
            } else if (choice == 1) {
                displayRadar();
            } else if (choice == 2) {
                int sortOpt = readInt("Sort by: 1.ID  2.Altitude  3.ETA  4.Speed  5.Priority: ", 1, 5);
                displayFlightsTable(sortOpt);
            } else if (choice == 3) {
                handleAddFlight();
            } else if (choice == 4) {
                handleSearchFlight();
            } else if (choice == 5) {
                handleRemoveFlight();
            } else if (choice == 6) {
                handleUpdateAltitude();
            } else if (choice == 7) {
                handleAlerts();
            } else if (choice == 8) {
                handleNextLanding();
            }
        }
    }
};

#endif
