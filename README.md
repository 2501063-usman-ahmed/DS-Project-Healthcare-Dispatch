# Intelligent Healthcare Decision Support and Emergency Dispatch

**Data Structures Lab (CS 216L): Semester Project, Topic 6 (Healthcare AI)**

Team: Muhammad Umar Kashif (2501019), Usman Ahmed (2501063), Maheen Arshad (2501085), Sara Mobeen (2501097)

## Short Description
In an emergency, delays and wrong decisions cost lives. This program follows **one emergency from the phone call
to the hospital** on a **real map of Islamabad**: it takes the caller's address, finds out how serious the case is,
sends the **nearest free ambulance to the most critical patient first**, drives it along the **shortest road route**
and drops the patient at the **nearest hospital**. It is written in C++ with an SFML GUI, and every data structure
was written by our team (no STL containers).

## Tech Stack
- **Language:** C++ (no STL: only `std::string`, `iostream` and `fstream`, as the spec allows)
- **GUI:** SFML 2.6 (graphics, window, system)
- **Data structures (all written by us):** Queue, Binary Tree, AVL Tree, Hash Table, Graph
- **Map:** real places and hospitals of Islamabad; map picture from OpenStreetMap
- **Tools:** Visual Studio 2022 or g++ with `make`

## Features (one screen for each step)
1. **Call Center**: type the patient's name, age and house/street address, then choose the **area**: every CDA
   sector of Islamabad (D-12, E-7 to E-12, F-5 to F-12, G-5 to G-16, H-8 to H-13, I-8 to I-16) plus Blue Area,
   Zero Point and Faizabad. Use the **< >** buttons or **click the area on the map**. The call joins the line of callers (**queue**, first come first served).
   *Answer Next Call* takes the caller who has waited longest.
2. **Assessment**: the operator asks the caller yes/no questions (**binary decision tree**). The answers give a
   severity from 1 to 10. Age is already taken in the Call Center, so the tree does not ask about it.
3. **Live Dispatch (automatic)**, two rules:
   - **Severity 7-10 (greater than 6) = URGENT:** the **nearest free ambulance is sent immediately** after saving
     (Dijkstra on the **graph** of Islamabad roads). If all ambulances are busy, the patient is first in line.
   - **Severity 1-6:** the patient goes into the **waiting list (AVL tree ordered by severity)**. When **more than 3**
     patients are waiting, they are compared and the free ambulances go to the **most severe first**.
     *Dispatch Now* lets the operator send them earlier.
   The ambulance moves on the map: first to the patient, then to the nearest hospital. When it arrives it becomes
   free there and the same two rules run again **automatically**.
4. **Patient Records**: every patient is stored in a **hash table** by ID. Search, see the address/status, update
   the severity (the waiting order changes at once) or delete a record.
5. **Map checks**: BFS rejects a call from a place with no road to any hospital. DFS checks that the map is connected.
6. **File handling**: everything (patients, ambulances on a trip, callers in line) is saved automatically and loaded
   again at start-up, so a trip continues where it stopped.
7. **Input validation**: number boxes only accept digits, ranges are checked, an area must be chosen on the map,
   and bad file lines are skipped so the program does not crash.

## Data Structures Used

| # | Structure | Type | What it stores | Used for | Why we chose it (and not the alternative) |
|---|-----------|------|----------------|----------|---------------------------------|
| 1 | Queue (linked, FIFO) | **Linear** | Incoming calls (name, age, address, area) | Callers waiting for the operator | Callers must be answered in the order they called. Enqueue and dequeue are O(1). An array would need shifting or a fixed size. |
| 2 | Binary Tree (linked) | Non-linear | Yes/no questions (internal nodes), results with severity (leaves) | Assessment of the caller | Each answer goes left or right, so a decision takes O(h) steps. An if-else chain would be hard-coded; the tree is loaded from a file. |
| 3 | AVL Tree | Non-linear | Patients waiting for an ambulance, ordered by severity (ties: who called first, smaller ID) | Deciding who gets the next free ambulance | Insert, delete and find-max stay O(log n). A plain BST becomes O(n) when patients arrive in sorted order. A sorted array needs O(n) inserts. |
| 4 | Hash Table (chaining) | Non-linear | Full patient records by ID (address, severity, status, ambulance, hospital) | Records screen, and finding the patient of an ambulance | O(1) average lookup by ID. Searching the AVL tree by ID would be O(n), because it is ordered by severity, not ID. |
| 5 | Graph (weighted, adjacency list) | Non-linear | 48 places of Islamabad: all sectors, Blue Area, Zero Point, Faizabad and 4 hospitals (nodes), roads with length in meters (edges) | Nearest ambulance, shortest route, nearest hospital | A road map is naturally a graph. An adjacency list uses less memory than a matrix because each place has only a few roads. |

**How the structures work together (one emergency):**
```
Call (name, age, address, area)  -->  QUEUE  -->  operator answers  -->  BINARY TREE questions  -->  severity
     -->  HASH TABLE (record by ID)  +  AVL TREE (waiting list by severity)
     -->  severity 7-10: dispatch at once        severity 1-6: wait until more than 3 are waiting
     -->  free ambulance  -->  most critical patient from AVL  -->  one Dijkstra on the GRAPH from the patient:
          nearest free ambulance + nearest hospital + route  -->  ambulance drives  -->  patient at hospital
     -->  ambulance free again  -->  next most critical patient is dispatched automatically
```

**Changes from our proposal:** the queue now holds *incoming calls waiting for the operator* (FIFO), and the AVL tree
holds *patients waiting for an ambulance* (by severity). This connects patient registration to dispatch: the severity
from the decision tree decides who gets an ambulance first. Each patient now has an address and an area on the map.

## How It Works (Flow Summary)
1. **Start:** all files in `data/` are loaded into the five structures, and the map picture from `assets/`.
2. **Input:** the user types into text boxes, clicks the map and presses buttons. Every value is checked before use.
3. **Process:**
   - A new call is checked with **BFS** (can this area reach a hospital?) and goes to the back of the **queue**.
   - *Answer Next Call* dequeues the first caller. The answers walk down the **binary tree** to a severity.
   - The patient goes into the **hash table** (by ID) and the **AVL tree** (waiting list).
   - After every save and every arrival, `autoDispatch()` runs. Rule 1: if the most critical waiting patient has
     severity 7 or more and an ambulance is free, send it at once. Rule 2: if more than 3 are waiting, keep sending:
     `dispatchWaitingPatients()` takes the right-most
     (most critical) node of the AVL tree, run **one Dijkstra** from the patient, choose the nearest free ambulance
     and the nearest hospital, and build the route ambulance → patient → hospital.
   - Every frame `updateAmbulances()` moves the ambulances. At the patient their status becomes "to hospital";
     at the hospital the patient is "at hospital", the ambulance is free and the next waiting patient is dispatched.
4. **Output:** the screens redraw every frame, the ambulances move on the map, and the status bar shows each event.
   The full step-by-step flow, with an example, is in **`FLOW.md`**.
5. **Save:** data is saved after every click and every pick-up/arrival. Events are added to `dispatch_log.txt`.

## Time Complexity

| Structure | Operation | Complexity |
|-----------|-----------|-----------|
| Binary Tree | answer a question / restart | O(1) |
| | full decision (root to leaf) | O(h) |
| | load from file, count nodes, height, delete | O(n), recursive |
| AVL Tree | insert, remove, get most critical | O(log n) |
| | list in priority order (reverse in-order) | O(n), recursive |
| Hash Table | insert, search, remove | O(1) average, O(n) worst case |
| | get all patients (for saving) | O(n + table size) |
| Graph | add location / add road | O(1) |
| | Dijkstra (simple array version) | O(V² + E) |
| | BFS (hospital reachable?) | O(V + E) |
| | DFS (count connected places), recursive | O(V + E) |
| Queue | enqueue, dequeue, peek, size | O(1) |
| | copy to array (display/saving) | O(n) |
| Dispatch | send one ambulance (Dijkstra + pick ambulance + build route) | O(V² + E + a) |
| | move all ambulances one frame | O(a) (plus a dispatch when one becomes free) |

Recursion is used for tree operations (build, delete, count, height, AVL insert/remove, traversal) and for DFS.
Loops are used for the queue, hash table chains, BFS and Dijkstra.

**Performance notes**
- Dijkstra uses a simple array instead of a priority queue: O(V²) is fast enough for a city map with fewer than 50 locations, and it is easier to explain.
- One Dijkstra run from the patient is enough. Roads are two-way, so it gives the distance to every ambulance and every hospital at once.
- Ambulances move faster than in real life (700 m per second) so a trip takes a few seconds in the demo. The ETA shown in messages uses a real city speed (about 36 km/h).
- The AVL tree keeps its height near log₂(n). With 1000 patients inserted in sorted order the height is only 10, while a plain BST would reach 1000 (checked in `tests/test_avl.cpp`).

## Testing
Each data structure has its own test program in `tests/`. They do not use the GUI or SFML. They check normal use and edge cases: an empty structure, one element, duplicates, missing items and bad files.

| Test file | Structure |
|---|---|
| `test_decision_tree.cpp` (+ `test_tree.txt`, `test_tree_bad.txt`) | Binary tree |
| `test_avl.cpp` | AVL tree |
| `test_hash_table.cpp` | Hash table |
| `test_graph.cpp` | Graph (Dijkstra, BFS, DFS, road length, loads the Islamabad map) |
| `test_queue.cpp` | Queue |

Run all of them with `make test`, or see "Running the tests on Windows" below.

## Folder Structure
```
HealthcareDispatch/
├── src/            main program and all classes (.h + .cpp)
│   ├── main.cpp               SFML GUI (screens, clicks, drawing)
│   ├── GuiWidgets.h/.cpp      Button and TextBox
│   ├── EmergencySystem.h/.cpp connects all 5 structures + file handling
│   ├── DecisionTree.h/.cpp    1. Binary Tree
│   ├── PatientAVL.h/.cpp      2. AVL Tree
│   ├── PatientHashTable.h/.cpp 3. Hash Table
│   ├── CityGraph.h/.cpp       4. Graph
│   ├── CallQueue.h/.cpp       5. Queue
│   ├── InputHelper.h/.cpp     text-to-number, validation, line splitting
│   └── Patient.h              Patient struct
├── tests/          a separate test program for each data structure
├── data/           all .txt data files
├── assets/         fonts (Inter, free SIL Open Font License) and islamabad_map.png (OpenStreetMap)
├── docs/           screenshots
├── FLOW.md         step-by-step flow of one emergency
├── Makefile
└── README.md
```

## How to Run

> The program must be started **from the project folder**, because it reads `data/` and `assets/` from there.
> Use **SFML 2.5 or 2.6** (SFML 3 has a different API).

### Linux / Ubuntu
```bash
sudo apt install g++ make libsfml-dev
make
./HealthcareDispatch
```
Run all data structure tests: `make test`

### Windows (Visual Studio 2022 + SFML 2.6)
1. Download **SFML 2.6.x – Visual C++ 17 (2022) – 64-bit** from sfml-dev.org and unzip it, for example to `C:\SFML`.
2. Create an **Empty C++ Project**, then add every `.cpp` and `.h` from `src/` to it. Do not add the files from `tests/`.
3. Set the toolbar to **x64**.
4. Right-click the project, choose **Properties**, and select **All Configurations** and **x64**:
   - C/C++ → General → Additional Include Directories: `C:\SFML\include`
   - Linker → General → Additional Library Directories: `C:\SFML\lib`
   - Debugging → Working Directory: the folder that contains `data` and `assets`

   You don't need to list the `.lib` files. The `#pragma comment(lib, ...)` lines at the top of `main.cpp` tell Visual Studio which ones to use.
5. Copy all the `.dll` files from `C:\SFML\bin` into the folder where the `.exe` is built (for example `x64\Debug`).
6. Press **Ctrl + F5**.

### Running the tests on Windows
1. Open **Developer Command Prompt for VS 2022**.
2. Go to the project folder and run, for example:
```bash
cl /EHsc tests\test_avl.cpp src\PatientAVL.cpp
```
```bash
test_avl.exe
```
For the other tests, use the source files listed in the Makefile's `test` target.

### Windows (MinGW g++)
Use the SFML build that matches your MinGW version:
```bash
g++ src/*.cpp -I C:/SFML/include -L C:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system -o HealthcareDispatch.exe
```

## Input / Output File Formats
Every file uses `|` between fields, one record per line. (That is why `|` cannot be typed in the GUI.)
`decision_tree.txt` must not contain empty lines.

| File | Format | Read/Write |
|------|--------|-----------|
| `patients.txt` | `id\|name\|age\|address\|locationId\|symptoms\|severity\|status\|ambulanceId\|hospitalId` (status: WAITING, AMBULANCE_SENT, TO_HOSPITAL, AT_HOSPITAL) | Both |
| `map_nodes.txt` | `id\|name\|isHospital(0/1)\|x\|y` (x, y = pixel on the map picture) | Read |
| `map_roads.txt` | `fromId\|toId\|lengthInMeters` | Read |
| `ambulances.txt` | `id\|locationId\|FREE or TO_PATIENT or TO_HOSPITAL\|patientId\|metersDriven` | Both |
| `decision_tree.txt` | pre-order: `Q\|question` or `R\|severity\|result` (YES subtree first, then NO) | Read |
| `pending_calls.txt` | `callId\|name\|age\|address\|locationId` (front of the line first) | Both |
| `dispatch_log.txt` | history: CALL, PATIENT, DISPATCH, PICKUP, ARRIVED | Write (append) |

**Sample input:** call from `Ayesha Malik`, age `67`, address `House 52, Street 11`, area `F-6`;
answer YES to "Is the patient unconscious or not breathing?" (severity 10).

**Sample output** (status bar and `dispatch_log.txt`):
```
Ambulance 1 sent to Ayesha Malik (severity 10) in F-6, arrives in about 5 min, then Polyclinic Hospital.
DISPATCH | Ambulance 1 | Patient 4 Ayesha Malik | severity 10 | Blue Area > F-6 > G-6 > Polyclinic Hospital | 5950 m
PICKUP   | Ambulance 1 | Patient 4 Ayesha Malik
ARRIVED  | Ambulance 1 | Patient 4 Ayesha Malik | Polyclinic Hospital
```

**About the map data:** the sector positions come from OpenStreetMap place search (a few undeveloped sectors such
as E-10, E-12, F-12 and I-12 were placed by hand from the sector grid). The 4 hospitals (PIMS, Polyclinic, Shifa,
Maroof) are real; their markers are moved a few pixels so labels do not overlap. Each sector has roads to the sectors
next to it. Road lengths are driving distances taken once from OpenStreetMap routing; where that route was a strange
detour, 1.4 x the straight-line distance is used. B-17 is left out because it is about 7 km west of the other sectors
and would make the map too small to read. The map picture is © OpenStreetMap contributors
(openstreetmap.org/copyright), and the program shows this credit on the map.

## Demo Walkthrough
1. **Call Center:** 4 callers are already in line. Press *Answer Next Call*.
2. **Assessment:** answer NO to every question for Hamza Khan (severity 2). The button says
   *Save Patient & Add to Waiting List*. Press it. Hamza waits: only 1 patient in the list, no ambulance yet.
3. Ayesha is answered automatically. Answer YES (severity 10). The button says *Save Patient & Send Ambulance Now*.
   Press it, and an ambulance leaves **immediately**. Bilal: NO, NO, YES, YES (9) and Zainab: NO, NO, NO, YES (8) are
   urgent too, so the other 2 ambulances are sent at once.
4. Add 3 more callers with low severity (for example NO to everything). Each time, pick the area with **< >** or by
   clicking the map. When the **4th** low-priority patient is saved, there are more than 3 waiting, so the list is sorted
   by severity and the free ambulances go to the **most severe first**.
5. Watch the map: an ambulance reaches the hospital, becomes free, and the rules run again automatically.
6. **Patient Records:** search an ID or click a row, change the severity of a waiting patient and see the order change.
   Deleting a patient while an ambulance is on the way is refused.
7. Close and reopen the program: callers, waiting patients and ambulances on a trip are all still there.

To reset the demo data, restore the files in `data/` from Git.

## Code Highlights
Triage ordering (AVL), `src/PatientAVL.cpp`:
```cpp
// true if patient A should be treated before patient B
bool PatientAVL::isMoreCritical(int severityA, int idA, int severityB, int idB)
{
    if (severityA != severityB)
        return severityA > severityB;
    return idA < idB;   // same severity: whoever arrived first
}
```
Automatic dispatch: most critical patient first, nearest free ambulance, `src/EmergencySystem.cpp`:
```cpp
while (!waitingPatients.isEmpty() && countFreeAmbulances() > 0)
{
    // AVL tree: the right-most node is the most critical patient (ties: who called first)
    int patientId;
    waitingPatients.getMostCritical(patientId);
    Patient* patient = patientTable.search(patientId);
    ...
    // ONE Dijkstra from the patient gives the distance to every ambulance AND every hospital
    cityMap.findShortestPaths(patient->locationId, distance, previous);
    int best = findNearestFreeAmbulance(distance);
    ...
}
```

## Screenshots
See the `docs/` folder: `screenshot_1_call_center.png`, `screenshot_2_assessment.png`, `screenshot_3_result.png`,
`screenshot_6_low_priority.png` (severity 2 goes to the waiting list), `screenshot_4_live_dispatch.png` (the 3 urgent patients were sent at once; Hamza, severity 2, waits) and `screenshot_5_records.png`.

## Requirement Checklist (Project Specification, Section 5)
| # | Requirement | Where it is met |
|---|---|---|
| 1 | C++, no STL | Only `<string>`, `<iostream>`, `<fstream>` and SFML are included. Even the square root used for drawing is our own (`squareRoot` in `main.cpp`) |
| 2 | 5 structures: 1 linear, the rest non-linear | Queue (linear); Binary Tree, AVL Tree, Hash Table, Graph (non-linear), all used in one connected flow |
| 3 | Each structure is a separate class with its own .h/.cpp, tested on its own | `src/DecisionTree`, `PatientAVL`, `PatientHashTable`, `CityGraph`, `CallQueue`, plus `tests/` |
| 4 | Recursion where natural, loops where better | Recursive: tree build/delete/count/height, AVL insert/remove/traversal, DFS. Loops: queue, hash chains, BFS, Dijkstra |
| 5 | SFML GUI connected to the real code; input checked; no crash | `main.cpp` calls `EmergencySystem`. Number boxes accept digits only, ranges are checked, bad file lines are skipped |
| 6 | Files saved and loaded | All 7 files in `data/`; auto-save after every click and every pick-up/arrival |
| 7 | Many files, clear names, comments with complexity | Every function has a comment that says what it does and its O(...) |
| 8 | Shared Git repository with commits by all members | Done by the team |

## Future Improvements
- Use a heap inside Dijkstra to get O((V + E) log V)
- Hospital bed capacity and specialities, so the "best" hospital is not just the nearest one
- Ambulances that follow every street of the map picture (now they drive straight between graph nodes)
- Add B-17, Bahria Town, DHA, Bani Gala and Rawalpindi on a bigger, zoomable map

---
*Note: this is a student project for learning data structures, not real medical advice.*
