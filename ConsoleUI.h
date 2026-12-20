#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <iomanip>
#include <iostream>
#include <string>
#include "AirspaceSystem.h"

class ConsoleUI {
private:
    AirspaceSystem& system;

    int readInt(const std::string& prompt, int lo, int hi) const {
        int val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val && val >= lo && val <= hi) return val;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Enter " << lo << " to " << hi << ".\n";
        }
    }

    std::string priorityLabel(int p) const {
        return (p == 1) ? "EMERGENCY" : (p == 2 ? "HIGH" : "NORMAL");
    }

public:
    ConsoleUI(AirspaceSystem& sys) : system(sys) {}

    void displayFlightsTable(int sortOpt) {
        LinkedList<Flight> list;
        system.getSortedFlights(sortOpt, list);
        if (list.isEmpty()) { std::cout << "No flights.\n"; return; }
        std::cout << "\n" << std::left
                  << std::setw(8) << "ID" << std::setw(11) << "Airline"
                  << std::setw(9) << "Route" << std::setw(8) << "Pos"
                  << std::setw(9) << "Alt" << std::setw(6) << "Spd"
                  << std::setw(5) << "ETA" << "Priority\n";
        for (int i = 0; i < list.getSize(); i++) {
            Flight f = list.get(i);
            std::cout << std::left
                      << std::setw(8) << f.flightId
                      << std::setw(11) << f.airline
                      << std::setw(9) << (f.origin + "->" + f.destination)
                      << std::setw(8) << (std::to_string(f.x) + "," + std::to_string(f.y))
                      << std::setw(9) << f.altitude
                      << std::setw(6) << f.speed
                      << std::setw(5) << f.eta
                      << priorityLabel(f.priority)
                      << (system.isFlightInAlert(f.flightId) ? " [!]" : "") << "\n";
        }
    }

    // --- Mariem's part: 20x20 ASCII radar (displayRadar) ---

    void run() {
        while (true) {
            std::cout << "\n=== STRATOS (Flights: " << system.getFlightCount()
                      << " | Alerts: " << system.getAlerts().getSize() << ") ===\n"
                      << "1.Radar 2.Table 3.Add 4.Search 5.Remove 6.Alt 7.Alerts 8.Land 0.Exit\n";
            int c = readInt("Choice: ", 0, 8);
            if (c == 0) break;
            if (c == 1) displayRadar();
            else if (c == 2) displayFlightsTable(readInt("Sort 1.ID 2.Alt 3.ETA 4.Spd 5.Prio: ", 1, 5));
            else if (c == 3) {
                std::string id, air, org, dst;
                std::cout << "ID Airline Origin Dest: ";
                std::cin >> id >> air >> org >> dst;
                int x = readInt("X(0-19): ", 0, 19), y = readInt("Y(0-19): ", 0, 19);
                int alt = readInt("Alt: ", 1000, 45000), spd = readInt("Spd: ", 150, 650);
                int eta = readInt("ETA: ", 1, 300), prio = readInt("Prio(1-3): ", 1, 3);
                std::cout << (system.addFlight(Flight(id, air, org, dst, x, y, alt, spd, eta, prio)) ? "Added.\n" : "Exists.\n");
            } else if (c == 4) {
                std::string id; std::cout << "ID: "; std::cin >> id;
                Flight* f = system.searchFlight(id);
                if (!f) std::cout << "Not found.\n";
                else std::cout << f->flightId << " " << f->airline << " (" << f->x << "," << f->y << ") " << f->altitude << "ft " << priorityLabel(f->priority) << "\n";
            } else if (c == 5) {
                std::string id; std::cout << "ID: "; std::cin >> id;
                std::cout << (system.removeFlight(id) ? "Removed.\n" : "Not found.\n");
            } else if (c == 6) {
                std::string id; std::cout << "ID: "; std::cin >> id;
                int alt = readInt("New alt: ", 1000, 45000);
                std::cout << (system.updateAltitude(id, alt) ? "Updated.\n" : "Not found.\n");
            } else if (c == 7) {
                LinkedList<CollisionAlert>& a = system.getAlerts();
                if (a.isEmpty()) std::cout << "No alerts.\n";
                else {
                    for (int i = 0; i < a.getSize(); i++)
                        std::cout << "[!] " << a.get(i).flightA << " <-> " << a.get(i).flightB << " | " << a.get(i).fix << "\n";
                    if (readInt("Resolve? (1=Yes,0=No): ", 0, 1) == 1)
                        std::cout << "Resolved " << system.resolveConflicts() << ".\n";
                }
            } else if (c == 8) {
                Flight f;
                if (system.processNextLanding(f))
                    std::cout << "Landed: " << f.flightId << " (" << priorityLabel(f.priority) << ")\n";
                else std::cout << "Queue empty.\n";
            }
        }
    }
};

#endif