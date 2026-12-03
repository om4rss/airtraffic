# Air Traffic Control System — Team Tracker

**Course:** Data Structures (C++)
**Deadline:** 20-12-2026
**Team Size:** 7 Members
**Goal:** Build a C++ console application that tracks flights, detects mid-air collision risks, schedules landings by priority, and displays flights sorted by multiple attributes using custom data structures (no STL containers).

---

## Team Task Split

| Member | Owned File(s) | Main Responsibilities | Status |
| :--- | :--- | :--- | :--- |
| **Person 1** | `Flight.h` | Define the `Flight`, `CollisionAlert`, and `FlightAction` structs, plus comparison operators (`<`, `>`, `==`, `!=`) used by the trees and sorting functions. | [ ] To Do |
| **Person 2** | `AVLTree.h` | Implement `TreeNode`, `BST`, and `AVLTree` (with `LL`, `RR`, `LR`, `RL` rotations) for $O(\log n)$ flight insertion, removal, search, and inorder traversal. | [ ] To Do |
| **Person 3** | `PriorityQueue.h` | Implement `Heap` and `PriorityQueue` to schedule landings by urgency (Emergency > High > Normal) and lowest ETA. | [ ] To Do |
| **Person 4** | `LinkedList.h`, `Stack.h` | Implement `LinkedList` to store active collision alerts and `Stack` to support undoing the last flight action. | [ ] To Do |
| **Person 5** | `GenericSort.h`, `AirspaceSystem.h` | Implement `genericSort` and the core `AirspaceSystem` engine: collision distance math, conflict resolution, simulation time step, and file save/load. | [ ] To Do |
| **Person 6** | `ConsoleUI.h`, `main.cpp` | Build the interactive console menu, input validation, formatted flight tables, and the 20x20 ASCII airspace radar. | [ ] To Do |
| **Person 7** | Project Report & Testing | Write the 1,000+ word report (no source code), run test cases for every feature, and prepare the presentation demo. | [ ] To Do |

---

## Milestones

- **By 07-12-2026:** Person 1, 2, 3, and 4 finish `Flight.h`, `AVLTree.h`, `PriorityQueue.h`, `LinkedList.h`, and `Stack.h`.
- **By 11-12-2026:** Person 5 and 6 integrate `AirspaceSystem.h`, `GenericSort.h`, `ConsoleUI.h`, and `main.cpp`.
- **By 15-12-2026:** Person 7 completes full testing (edge cases, duplicate IDs, empty queue, collision triggers) and drafts the report.
- **By 18-12-2026:** Whole team reviews the report (check word count >= 1,000, zero source code inside) and rehearses the live demo.
- **20-12-2026:** Final submission and presentation.

---

## Report Outline (For Person 7)

> **Rules:** At least **1,000 words**. **Do not include any C++ source code.** Use diagrams, tables, and plain explanations.

1. **Introduction & Problem Statement (~150 words)**
   - What the Air Traffic Control & Collision Prevention System does and why fast lookup, priority scheduling, and conflict detection matter.
2. **System Design & Domain Classes (~200 words)**
   - Explain `Flight`, `CollisionAlert`, `FlightAction`, and `AirspaceSystem` (attributes, relationships, and how they work together).
3. **Data Structures Analysis (~350 words)**
   - **AVL Tree (`AVLTree` extending `BST`):** Why we chose a self-balancing tree over an unbalanced BST; how rotations keep height $O(\log n)$ for add, remove, and search.
   - **Heap & Priority Queue (`PriorityQueue`):** How a binary heap orders flights by priority and ETA in $O(\log n)$ time.
   - **Linked List & Stack (`LinkedList`, `Stack`):** Why a linked list fits dynamic collision alerts and why a stack fits undo history ($O(1)$ push/pop).
   - **Generic Sort:** How selection-based generic sorting displays flights by Flight ID, Altitude, ETA, Speed, or Priority.
4. **Complexity Summary Table (~100 words)**
   - Table comparing time and space complexity (Best, Average, Worst) for each structure's main operations.
5. **User Interface & Testing (~200 words)**
   - Describe the 20x20 ASCII radar, menu flow, sample test scenarios (adding a colliding flight, auto-resolving, undoing, stepping simulation), and conclusions.
