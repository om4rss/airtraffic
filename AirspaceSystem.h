#ifndef AIRSPACESYSTEM_H
#define AIRSPACESYSTEM_H

#include <string>
#include "Flight.h"
#include "AVLTree.h"
#include "PriorityQueue.h"
#include "LinkedList.h"
#include "GenericSort.h"

// ---------------------------------------------------------------------------
// AirspaceSystem: core engine for Stratos.
//
//   AVLTree<Flight>             master store, keyed by flightId   O(log n)
//   PriorityQueue               landing order (priority, then ETA)
//   LinkedList<CollisionAlert>  active collision alerts
//   genericSort                 multi-attribute sorted views
//
// Every mutation (add / remove / update altitude) follows the same flow:
//   AVL update -> rebuildLandingQueue() -> detectCollisions()
//
// Dependency API assumed (see "Adapter layer" below; if a teammate's
// final API differs, only those helpers need to change):
//   AVLTree<Flight>:   insert(const Flight&), remove(const Flight&),
//                      Flight* search(const Flight&) (nullptr if missing),
//                      inorder(LinkedList<Flight>&)  // appends in ID order
//   LinkedList<T>:     append(const T&), clear(), Node<T>* getHead(),
//                      Node<T> has public `data` and `next`
//   PriorityQueue:     push(const Flight&), Flight pop(), bool isEmpty()
//                      (min-ordered by priority, then ETA)
//   genericSort:       template<class T> genericSort(T arr[], int n,
//                          bool (*less)(const T&, const T&))
// ---------------------------------------------------------------------------

// Sort keys for getSortedFlights()
enum SortKey {
    SORT_BY_ID = 1,
    SORT_BY_ALTITUDE,
    SORT_BY_ETA,
    SORT_BY_SPEED,
    SORT_BY_PRIORITY
};

// Collision / resolution parameters
const int COLLISION_DX_LIMIT  = 2;     // dx <= 2
const int COLLISION_DY_LIMIT  = 2;     // dy <= 2
const int COLLISION_ALT_LIMIT = 1000;  // altDiff < 1000 ft
const int RESOLVE_ALT_BUMP    = 2000;  // +2000 ft for the lower-priority flight

namespace airspace_detail {

inline int absDiff(int a, int b) {
    return a > b ? a - b : b - a;
}

// Comparators for genericSort (strict "less than")
inline bool lessById(const Flight& a, const Flight& b)       { return a.flightId < b.flightId; }
inline bool lessByAltitude(const Flight& a, const Flight& b) { return a.altitude < b.altitude; }
inline bool lessByEta(const Flight& a, const Flight& b)      { return a.eta < b.eta; }
inline bool lessBySpeed(const Flight& a, const Flight& b)    { return a.speed < b.speed; }
inline bool lessByPriority(const Flight& a, const Flight& b) {
    // 1 = Emergency is most urgent, so a smaller number sorts first.
    return a.priority < b.priority;
}

// True when two flights satisfy the collision rule.
inline bool inConflict(const Flight& a, const Flight& b) {
    return absDiff(a.x, b.x) <= COLLISION_DX_LIMIT &&
           absDiff(a.y, b.y) <= COLLISION_DY_LIMIT &&
           absDiff(a.altitude, b.altitude) < COLLISION_ALT_LIMIT;
}

// True when `a` is the LOWER-priority flight of the pair (the one that climbs).
// Larger priority number = less urgent. Ties: later ETA is less urgent,
// then larger flightId, so the choice is always deterministic.
inline bool isLowerPriority(const Flight& a, const Flight& b) {
    if (a.priority != b.priority) return a.priority > b.priority;
    if (a.eta != b.eta)           return a.eta > b.eta;
    return a.flightId > b.flightId;
}

} // namespace airspace_detail

class AirspaceSystem {
private:
    AVLTree<Flight>            flights;
    PriorityQueue              landingQueue;
    LinkedList<CollisionAlert> alerts;
    int                        flightCount;

    // ======================= Adapter layer ================================
    // The only place that touches the teammates' container APIs.

    Flight* findFlight(const std::string& id) {
        Flight key;
        key.flightId = id;
        return flights.search(key);
    }

    // Copy every flight (ascending flightId) into a new[] array.
    // Caller owns the result and must delete[] it. Returns nullptr when empty.
    Flight* snapshot(int& n) {
        n = 0;
        if (flightCount <= 0) return nullptr;

        LinkedList<Flight> collected;
        flights.inorder(collected);

        Flight* arr = new Flight[flightCount];
        int i = 0;
        for (Node<Flight>* cur = collected.getHead(); cur != nullptr && i < flightCount; cur = cur->next) {
            arr[i++] = cur->data;
        }
        n = i;
        return arr;
    }

    void clearQueue() {
        while (!landingQueue.isEmpty()) landingQueue.pop();
    }

    // ======================= Internal helpers =============================

    static std::string toString(int v) {
        // std::to_string avoided for older MinGW toolchains.
        if (v == 0) return "0";
        bool neg = v < 0;
        unsigned int u = neg ? (unsigned int)(-(long long)v) : (unsigned int)v;
        std::string s;
        while (u > 0) { s.insert(s.begin(), (char)('0' + u % 10)); u /= 10; }
        return neg ? "-" + s : s;
    }

    // Runs one pass: re-detects, then raises the lower-priority flight of each
    // alert that is still a live conflict. Returns the number of climbs made.
    int resolvePass() {
        detectCollisions();

        int climbs = 0;
        for (Node<CollisionAlert>* cur = alerts.getHead(); cur != nullptr; cur = cur->next) {
            Flight* a = findFlight(cur->data.flightA);
            Flight* b = findFlight(cur->data.flightB);
            if (a == nullptr || b == nullptr) continue;

            // An earlier climb in this pass may already have separated them.
            if (!airspace_detail::inConflict(*a, *b)) continue;

            Flight* lower = airspace_detail::isLowerPriority(*a, *b) ? a : b;
            lower->altitude += RESOLVE_ALT_BUMP;
            ++climbs;
        }
        return climbs;
    }

    // Non-copyable: owns tree, queue and list.
    AirspaceSystem(const AirspaceSystem&) = delete;
    AirspaceSystem& operator=(const AirspaceSystem&) = delete;

public:
    AirspaceSystem() : flightCount(0) {}

    // ----------------------- Flight management ----------------------------

    // Adds a flight. Returns false for an empty or duplicate flightId.
    bool addFlight(const Flight& f) {
        if (f.flightId.empty()) return false;
        if (findFlight(f.flightId) != nullptr) return false;

        flights.insert(f);
        ++flightCount;

        rebuildLandingQueue();
        detectCollisions();
        return true;
    }

    // Removes a flight by ID. Returns false if it does not exist.
    bool removeFlight(const std::string& flightId) {
        if (findFlight(flightId) == nullptr) return false;

        Flight key;
        key.flightId = flightId;
        flights.remove(key);
        --flightCount;

        rebuildLandingQueue();
        detectCollisions();
        return true;
    }

    // Returns a pointer to the stored flight, or nullptr if not found.
    Flight* searchFlight(const std::string& flightId) {
        return findFlight(flightId);
    }

    // Sets a new altitude (feet). Returns false if the flight is missing or
    // the altitude is negative.
    bool updateAltitude(const std::string& flightId, int newAltitude) {
        if (newAltitude < 0) return false;

        Flight* f = findFlight(flightId);
        if (f == nullptr) return false;

        f->altitude = newAltitude;

        rebuildLandingQueue();
        detectCollisions();
        return true;
    }

    // Rebuilds the landing heap from the AVL tree (priority, then lowest ETA).
    void rebuildLandingQueue() {
        clearQueue();

        int n = 0;
        Flight* arr = snapshot(n);
        for (int i = 0; i < n; ++i) landingQueue.push(arr[i]);
        delete[] arr;
    }

    // ----------------------- Collision handling ---------------------------

    // Rebuilds the alert list from scratch. Pairwise O(n^2).
    // Returns the number of alerts found.
    int detectCollisions() {
        alerts.clear();

        int n = 0;
        Flight* arr = snapshot(n);
        int found = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (!airspace_detail::inConflict(arr[i], arr[j])) continue;

                const Flight& lower =
                    airspace_detail::isLowerPriority(arr[i], arr[j]) ? arr[i] : arr[j];

                std::string fix = "Raise " + lower.flightId + " to " +
                                  toString(lower.altitude + RESOLVE_ALT_BUMP) + " ft";

                alerts.append(CollisionAlert(
                    arr[i].flightId, arr[j].flightId,
                    airspace_detail::absDiff(arr[i].altitude, arr[j].altitude),
                    fix));
                ++found;
            }
        }

        delete[] arr;
        return found;
    }

    // Raises the lower-priority flight of each conflicting pair by +2000 ft,
    // repeating until the airspace is clear. A climb can move a flight into a
    // third aircraft, so passes repeat; the pass count is capped so the call
    // always terminates. Returns the total number of altitude changes.
    int resolveConflicts() {
        int total = 0;
        int maxPasses = flightCount + 1;

        for (int pass = 0; pass < maxPasses; ++pass) {
            int climbs = resolvePass();
            if (climbs == 0) break;
            total += climbs;
        }

        if (total > 0) rebuildLandingQueue();
        detectCollisions();  // leave the alert list reflecting the final state
        return total;
    }

    // ----------------------- Landing --------------------------------------

    // Pops the most urgent flight (lowest priority number, then lowest ETA),
    // removes it from the airspace and returns it via `landed`.
    // Returns false when no flights are waiting.
    bool processNextLanding(Flight& landed) {
        if (landingQueue.isEmpty()) return false;

        Flight next = landingQueue.pop();
        removeFlight(next.flightId);  // also refreshes queue and alerts
        landed = next;
        return true;
    }

    // ----------------------- Queries --------------------------------------

    // Fills `out` with all flights sorted by the chosen SortKey (ascending).
    // Unknown keys fall back to flightId order.
    void getSortedFlights(int sortBy, LinkedList<Flight>& out) {
        out.clear();

        int n = 0;
        Flight* arr = snapshot(n);

        if (n > 1) {
            switch (sortBy) {
                case SORT_BY_ALTITUDE: genericSort(arr, n, airspace_detail::lessByAltitude); break;
                case SORT_BY_ETA:      genericSort(arr, n, airspace_detail::lessByEta);      break;
                case SORT_BY_SPEED:    genericSort(arr, n, airspace_detail::lessBySpeed);    break;
                case SORT_BY_PRIORITY: genericSort(arr, n, airspace_detail::lessByPriority); break;
                case SORT_BY_ID:
                default:               genericSort(arr, n, airspace_detail::lessById);       break;
            }
        }

        for (int i = 0; i < n; ++i) out.append(arr[i]);
        delete[] arr;
    }

    int getFlightCount() const {
        return flightCount;
    }

    // True when the flight appears in any active collision alert.
    bool isFlightInAlert(const std::string& flightId) {
        for (Node<CollisionAlert>* cur = alerts.getHead(); cur != nullptr; cur = cur->next) {
            if (cur->data.flightA == flightId || cur->data.flightB == flightId) return true;
        }
        return false;
    }

    // Read access for the UI (alert table).
    LinkedList<CollisionAlert>& getAlerts() {
        return alerts;
    }

    
};

#endif
