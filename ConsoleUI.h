#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <iomanip>
#include <iostream>
#include <string>
#include "AirspaceSystem.h"

class ConsoleUI {
private:
    AirspaceSystem& system;

public:
    ConsoleUI(AirspaceSystem& sys) : system(sys) {}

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

    // --- Hagar's part: console menu, input validation, sorted table, handlers, and run() ---
};

#endif
