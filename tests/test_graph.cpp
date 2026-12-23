// Tests the City Graph (Dijkstra, BFS, DFS) on its own (no GUI).
#include <iostream>
#include "../src/CityGraph.h"
using namespace std;

int passed = 0, failed = 0;

void check(bool condition, string testName)
{
    if (condition) { cout << "  PASS  " << testName << endl; passed++; }
    else           { cout << "  FAIL  " << testName << endl; failed++; }
}

int main()
{
    cout << "=== Graph tests ===" << endl;
    CityGraph map;
    int distance[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];
    int path[MAX_LOCATIONS];

    check(map.getLocationCount() == 0, "new map is empty");
    check(map.countReachableDFS(0) == 0, "DFS on empty map returns 0");
    check(!map.canReachHospitalBFS(0), "BFS on empty map returns false");

    //   A --1-- B --1-- C(hospital)
    //   |               |
    //   +-------5-------+        D (no roads), E (hospital)
    map.addLocation("A", false, 0, 0);    // 0
    map.addLocation("B", false, 0, 0);    // 1
    map.addLocation("C", true, 0, 0);     // 2
    map.addLocation("D", false, 0, 0);    // 3
    map.addLocation("E", true, 0, 0);     // 4
    check(map.addRoad(0, 1, 1), "add road A-B");
    check(map.addRoad(1, 2, 1), "add road B-C");
    check(map.addRoad(0, 2, 5), "add road A-C");
    check(!map.addRoad(0, 99, 3), "road to invalid location is rejected");
    check(!map.addRoad(0, 1, -2), "negative distance is rejected");

    map.findShortestPaths(0, distance, previous);
    check(distance[2] == 2, "shortest A to C is 2 (through B), not 5");
    check(distance[3] == INFINITE_DISTANCE, "D cannot be reached");

    int length = map.buildPathToSource(2, previous, path);
    check(length == 3 && path[0] == 2 && path[1] == 1 && path[2] == 0, "path is C <- B <- A");
    check(map.findNearestHospital(distance) == 2, "nearest hospital from A is C");

    check(map.canReachHospitalBFS(0), "BFS: A can reach a hospital");
    check(!map.canReachHospitalBFS(3), "BFS: D cannot reach a hospital");
    check(map.countReachableDFS(0) == 3, "DFS: A reaches 3 locations");
    check(map.countReachableDFS(3) == 1, "DFS: D only reaches itself");
    check(map.getRoadDistance(1, 2) == 1 && map.getRoadDistance(2, 1) == 1, "road B-C has length 1 both ways");
    check(map.getRoadDistance(0, 3) == -1, "there is no road A-D");

    check(map.loadFromFiles("../data/map_nodes.txt", "../data/map_roads.txt") ||
          map.loadFromFiles("data/map_nodes.txt", "data/map_roads.txt"), "loads the real map files");
    check(map.getLocationCount() == 48, "Islamabad map has 48 locations (all sectors + hospitals)");
    check(map.countReachableDFS(0) == 48, "DFS: every place in Islamabad is connected");

    cout << "Passed: " << passed << "  Failed: " << failed << endl << endl;
    return failed;
}
