#include "CityGraph.h"
#include "InputHelper.h"
#include <fstream>

CityGraph::CityGraph()
{
    locationCount = 0;
}

CityGraph::~CityGraph()
{
    clear();
}

bool CityGraph::addLocation(string name, bool isHospital, float x, float y)
{
    if (locationCount >= MAX_LOCATIONS)
        return false;

    locations[locationCount].name = name;
    locations[locationCount].isHospital = isHospital;
    locations[locationCount].x = x;
    locations[locationCount].y = y;
    locations[locationCount].firstEdge = nullptr;
    locationCount++;
    return true;
}

void CityGraph::addEdgeOneWay(int fromLocation, int toLocation, int distance)
{
    Edge* newEdge = new Edge;
    newEdge->toLocation = toLocation;
    newEdge->distance = distance;
    newEdge->next = locations[fromLocation].firstEdge;   // insert at head of list
    locations[fromLocation].firstEdge = newEdge;
}

bool CityGraph::addRoad(int fromLocation, int toLocation, int distance)
{
    if (!isValidLocation(fromLocation) || !isValidLocation(toLocation))
        return false;
    if (distance <= 0 || fromLocation == toLocation)
        return false;

    addEdgeOneWay(fromLocation, toLocation, distance);
    addEdgeOneWay(toLocation, fromLocation, distance);   // roads go both ways
    return true;
}

bool CityGraph::loadFromFiles(string nodesFileName, string roadsFileName)
{
    clear();

    ifstream nodesFile(nodesFileName);
    if (!nodesFile.is_open())
        return false;

    string line;
    string parts[5];
    // format: id|name|isHospital(0/1)|x|y
    while (getline(nodesFile, line))
    {
        if (splitLine(line, parts, 5) < 5)     // skips empty or short lines
            continue;

        int id, hospitalFlag, x, y;
        if (!textToNumber(parts[0], id) || !textToNumber(parts[2], hospitalFlag) ||
            !textToNumber(parts[3], x) || !textToNumber(parts[4], y))
            continue;
        if (id != locationCount)     // IDs must be 0, 1, 2 ... in order
            continue;
        addLocation(parts[1], hospitalFlag == 1, (float)x, (float)y);
    }
    nodesFile.close();

    ifstream roadsFile(roadsFileName);
    if (!roadsFile.is_open())
        return false;

    // format: fromId|toId|distance
    while (getline(roadsFile, line))
    {
        if (splitLine(line, parts, 3) < 3)
            continue;

        int fromId, toId, distance;
        if (textToNumber(parts[0], fromId) && textToNumber(parts[1], toId) &&
            textToNumber(parts[2], distance))
            addRoad(fromId, toId, distance);
    }
    roadsFile.close();

    return locationCount > 0;
}

void CityGraph::findShortestPaths(int source, int distance[], int previous[])
{
    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < locationCount; i++)
    {
        distance[i] = INFINITE_DISTANCE;
        previous[i] = -1;
        visited[i] = false;
    }
    if (!isValidLocation(source))
        return;
    distance[source] = 0;

    for (int step = 0; step < locationCount; step++)
    {
        // pick the closest location that is not finished yet
        int closest = -1;
        for (int i = 0; i < locationCount; i++)
        {
            if (!visited[i] && distance[i] != INFINITE_DISTANCE)
            {
                if (closest == -1 || distance[i] < distance[closest])
                    closest = i;
            }
        }
        if (closest == -1)
            break;      // the rest cannot be reached
        visited[closest] = true;

        // relax all roads going out of 'closest'
        Edge* road = locations[closest].firstEdge;
        while (road != nullptr)
        {
            int neighbour = road->toLocation;
            int newDistance = distance[closest] + road->distance;
            if (!visited[neighbour] && newDistance < distance[neighbour])
            {
                distance[neighbour] = newDistance;
                previous[neighbour] = closest;
            }
            road = road->next;
        }
    }
}

int CityGraph::buildPathToSource(int target, int previous[], int path[])
{
    int length = 0;
    int current = target;
    while (current != -1 && length < MAX_LOCATIONS)
    {
        path[length] = current;
        length++;
        current = previous[current];
    }
    return length;
}

int CityGraph::findNearestHospital(int distance[])
{
    int bestHospital = -1;
    for (int i = 0; i < locationCount; i++)
    {
        if (locations[i].isHospital && distance[i] != INFINITE_DISTANCE)
        {
            if (bestHospital == -1 || distance[i] < distance[bestHospital])
                bestHospital = i;
        }
    }
    return bestHospital;
}

int CityGraph::getRoadDistance(int fromLocation, int toLocation)
{
    if (!isValidLocation(fromLocation))
        return -1;
    // walk the adjacency list of 'fromLocation'
    for (Edge* road = locations[fromLocation].firstEdge; road != nullptr; road = road->next)
    {
        if (road->toLocation == toLocation)
            return road->distance;
    }
    return -1;
}

bool CityGraph::canReachHospitalBFS(int start)
{
    if (!isValidLocation(start))
        return false;

    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < locationCount; i++)
        visited[i] = false;

    // a simple array used as a queue for BFS
    int waitingList[MAX_LOCATIONS];
    int frontIndex = 0;
    int backIndex = 0;

    waitingList[backIndex] = start;
    backIndex++;
    visited[start] = true;

    while (frontIndex < backIndex)
    {
        int current = waitingList[frontIndex];
        frontIndex++;

        if (locations[current].isHospital)
            return true;

        Edge* road = locations[current].firstEdge;
        while (road != nullptr)
        {
            if (!visited[road->toLocation])
            {
                visited[road->toLocation] = true;
                waitingList[backIndex] = road->toLocation;
                backIndex++;
            }
            road = road->next;
        }
    }
    return false;
}

int CityGraph::countReachableDFS(int start)
{
    if (!isValidLocation(start))
        return 0;

    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < locationCount; i++)
        visited[i] = false;
    return visitDFS(start, visited);
}

// Recursive DFS: visit this location, then each unvisited neighbour
int CityGraph::visitDFS(int location, bool visited[])
{
    visited[location] = true;
    int count = 1;

    Edge* road = locations[location].firstEdge;
    while (road != nullptr)
    {
        if (!visited[road->toLocation])
            count += visitDFS(road->toLocation, visited);
        road = road->next;
    }
    return count;
}

int CityGraph::getLocationCount()
{
    return locationCount;
}

bool CityGraph::isValidLocation(int id)
{
    return id >= 0 && id < locationCount;
}

string CityGraph::getName(int id)
{
    if (!isValidLocation(id))
        return "Unknown";
    return locations[id].name;
}

bool CityGraph::isHospital(int id)
{
    return isValidLocation(id) && locations[id].isHospital;
}

float CityGraph::getX(int id)
{
    return locations[id].x;
}

float CityGraph::getY(int id)
{
    return locations[id].y;
}

Edge* CityGraph::getFirstEdge(int id)
{
    if (!isValidLocation(id))
        return nullptr;
    return locations[id].firstEdge;
}

void CityGraph::clear()
{
    for (int i = 0; i < locationCount; i++)
    {
        Edge* current = locations[i].firstEdge;
        while (current != nullptr)
        {
            Edge* nextEdge = current->next;
            delete current;
            current = nextEdge;
        }
        locations[i].firstEdge = nullptr;
    }
    locationCount = 0;
}
