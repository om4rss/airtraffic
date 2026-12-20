#include "AirspaceSystem.h"
#include "ConsoleUI.h"

int main() {
    AirspaceSystem system;
    system.addFlight(Flight("EGY102", "EgyptAir", "CAI", "LHR", 4, 7, 32000, 480, 35, 3));
    system.addFlight(Flight("EK404", "Emirates", "DXB", "JFK", 5, 8, 32400, 510, 25, 2));
    system.addFlight(Flight("LH710", "Lufthansa", "FRA", "CAI", 13, 14, 36000, 495, 18, 3));
    system.addFlight(Flight("BA215", "BritishAir", "LHR", "DXB", 14, 13, 35500, 505, 12, 1));
    system.addFlight(Flight("AF308", "AirFrance", "CDG", "IST", 9, 10, 28000, 460, 42, 3));
    system.addFlight(Flight("QR901", "QatarAir", "DOH", "MAD", 3, 16, 38000, 520, 8, 2));

    ConsoleUI ui(system);
    ui.run();

    return 0;
}
