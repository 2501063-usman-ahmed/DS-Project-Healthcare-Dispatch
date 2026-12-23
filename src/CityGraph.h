#ifndef CITY_GRAPH_H
#define CITY_GRAPH_H

#include <string>
using namespace std;

// DATA STRUCTURE 5: GRAPH (weighted, undirected, adjacency list)
// Nodes = places in Islamabad (sectors) and hospitals. Edges = roads, weight = road length in meters.
// Algorithms: Dijkstra (shortest path), BFS (can we reach a hospital?),
// DFS (recursive, how many locations are connected).

const int MAX_LOCATIONS = 60;
const int INFINITE_DISTANCE = 1000000000;

struct Edge
{
    int toLocation;
    int distance;
    Edge* next;
};

struct Location
{
    string name;
    bool isHospital;
    float x;            // position used to draw the map in the GUI
    float y;
    Edge* firstEdge;    // head of this location's adjacency list
};

class CityGraph
{
public:
    // Creates an empty map. O(1)
    CityGraph();

    // Frees all edges. O(V + E)
    ~CityGraph();

    // Adds a location; its ID is its position (0, 1, 2 ...). Returns false if full. O(1)
    bool addLocation(string name, bool isHospital, float x, float y);

    // Adds a two-way road. Returns false if an ID is invalid or distance <= 0. O(1)
    bool addRoad(int fromLocation, int toLocation, int distance);

    // Loads locations and roads from the two map files. Returns false on error. O(V + E)
    bool loadFromFiles(string nodesFileName, string roadsFileName);

    // Dijkstra: fills distance[] and previous[] for every location starting from 'source'.
    // Simple array version without a priority queue. O(V^2 + E)
    void findShortestPaths(int source, int distance[], int previous[]);

    // Uses previous[] from Dijkstra to write the path target -> ... -> source into path[].
    // Returns the path length. O(V)
    int buildPathToSource(int target, int previous[], int path[]);

    // The hospital with the smallest distance[] value, or -1 if none is reachable. O(V)
    int findNearestHospital(int distance[]);

    // Length of the direct road between two locations, or -1 if there is no such road. O(degree)
    int getRoadDistance(int fromLocation, int toLocation);

    // BFS: true if any hospital can be reached from 'start'. O(V + E)
    bool canReachHospitalBFS(int start);

    // DFS (recursive): how many locations can be reached from 'start', including itself. O(V + E)
    int countReachableDFS(int start);

    // Getters used by the GUI. All O(1)
    int getLocationCount();
    bool isValidLocation(int id);
    string getName(int id);
    bool isHospital(int id);
    float getX(int id);
    float getY(int id);
    Edge* getFirstEdge(int id);

    // Removes all locations and roads. O(V + E)
    void clear();

private:
    Location locations[MAX_LOCATIONS];
    int locationCount;

    void addEdgeOneWay(int fromLocation, int toLocation, int distance);   // adds to the list head, O(1)
    int visitDFS(int location, bool visited[]);                           // recursive DFS, O(V + E)
};

#endif
