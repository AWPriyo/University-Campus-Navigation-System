// ================================================================
// EAST WEST UNIVERSITY CAMPUS NAVIGATION AND NETWORK OPTIMIZATION
// Academic Algorithm Project | C++17
// Algorithms: Dijkstra, Prim and Quick Sort
// All campus distances are simulated, not surveyed measurements.
// ================================================================

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;

const int TOTAL_LOCATIONS = 7;
const int INF = numeric_limits<int>::max();

const string locationNames[TOTAL_LOCATIONS] = {
    "Main Gate",
    "Cafeteria",
    "Central Library",
    "CSE Labs",
    "Admission Office",
    "Playground",
    "Auditorium"
};

// A symmetric adjacency matrix represents an undirected graph.
// Zero means there is no direct connection between two locations.
const int campusMap[TOTAL_LOCATIONS][TOTAL_LOCATIONS] = {
    {0, 60, 140, 0, 0, 0, 0},
    {60, 0, 75, 180, 0, 0, 0},
    {140, 75, 0, 95, 110, 0, 0},
    {0, 180, 95, 0, 0, 120, 280},
    {0, 0, 110, 0, 0, 50, 0},
    {0, 0, 0, 120, 50, 0, 160},
    {0, 0, 0, 280, 0, 160, 0}
};

struct LocationInfo {
    string name;
    int distance;
};

struct ShortestPathResult {
    vector<int> distance;
    vector<int> parent;
};

struct NetworkEdge {
    int from;
    int to;
    int weight;
};

struct NetworkResult {
    vector<NetworkEdge> edges;
    int totalCable = 0;
    bool connected = false;
};

// -------------------- Interface utilities -----------------------

void printLine(char symbol = '=', int width = 64) {
    cout << string(width, symbol) << '\n';
}

void printHeading(const string& heading) {
    cout << '\n';
    printLine();
    cout << heading << '\n';
    printLine();
}

// Read a complete line to reject letters, decimals and extra tokens.
// Return false on end-of-input so redirected input cannot loop forever.
bool readInteger(const string& prompt, int minimum, int maximum, int& value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        istringstream input(line);
        int number;
        char extra;
        if (input >> number && !(input >> extra)) {
            if (number >= minimum && number <= maximum) {
                value = number;
                return true;
            }
        }
        cout << "Invalid input. Enter an integer from "
             << minimum << " to " << maximum << ".\n";
    }
}

void showLocations() {
    printHeading("AVAILABLE CAMPUS LOCATIONS");
    for (int i = 0; i < TOTAL_LOCATIONS; ++i) {
        cout << i << ". " << locationNames[i] << '\n';
    }
    printLine('-');
}

bool selectLocation(const string& prompt, int& location) {
    return readInteger(prompt, 0, TOTAL_LOCATIONS - 1, location);
}

string distanceText(int distance) {
    if (distance == INF) {
        return "Unreachable";
    }
    return to_string(distance) + " m";
}

// -------------------- Dijkstra's algorithm ----------------------
// Greedy method: permanently select the closest unvisited vertex.
// Matrix implementation: O(V^2) time and O(V) auxiliary space.

int findClosestNode(const vector<int>& distance,
                    const vector<bool>& visited) {
    int closest = -1;
    for (int node = 0; node < TOTAL_LOCATIONS; ++node) {
        if (!visited[node] && distance[node] != INF) {
            if (closest == -1 || distance[node] < distance[closest]) {
                closest = node;
            }
        }
    }
    return closest;
}

ShortestPathResult dijkstra(int source) {
    ShortestPathResult result;
    result.distance.assign(TOTAL_LOCATIONS, INF);
    result.parent.assign(TOTAL_LOCATIONS, -1);
    vector<bool> visited(TOTAL_LOCATIONS, false);
    result.distance[source] = 0;

    for (int step = 0; step < TOTAL_LOCATIONS; ++step) {
        int current = findClosestNode(result.distance, visited);
        if (current == -1) {
            break;
        }
        visited[current] = true;

        // Relax each existing edge from the selected vertex.
        for (int neighbor = 0; neighbor < TOTAL_LOCATIONS; ++neighbor) {
            int weight = campusMap[current][neighbor];
            if (visited[neighbor] || weight <= 0) {
                continue;
            }
            if (result.distance[current] > INF - weight) {
                continue;
            }
            int candidate = result.distance[current] + weight;
            if (candidate < result.distance[neighbor]) {
                result.distance[neighbor] = candidate;
                result.parent[neighbor] = current;
            }
        }
    }
    return result;
}

vector<int> reconstructPath(const ShortestPathResult& result,
                            int destination) {
    vector<int> path;
    if (result.distance[destination] == INF) {
        return path;
    }
    for (int node = destination; node != -1; node = result.parent[node]) {
        path.push_back(node);
    }
    reverse(path.begin(), path.end());
    return path;
}

void printPath(const vector<int>& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        if (i != 0) {
            cout << " -> ";
        }
        cout << locationNames[path[i]];
    }
    cout << '\n';
}

void findShortestPath(int source, int destination) {
    ShortestPathResult result = dijkstra(source);
    printHeading("NAVIGATION ROUTE AND DISTANCE RESULT");
    cout << "Source: " << locationNames[source] << '\n';
    cout << "Destination: " << locationNames[destination] << '\n';
    if (result.distance[destination] == INF) {
        cout << "No path exists between these locations.\n";
        return;
    }
    vector<int> path = reconstructPath(result, destination);
    cout << "Total Distance: " << result.distance[destination]
         << " meters\n";
    cout << "Path: ";
    printPath(path);
    cout << "Number of connections: " << path.size() - 1 << '\n';
    printLine('-');
    for (size_t i = 1; i < path.size(); ++i) {
        int from = path[i - 1];
        int to = path[i];
        cout << locationNames[from] << " -> " << locationNames[to]
             << ": " << campusMap[from][to] << " m\n";
    }
}

bool shortestPathMenu() {
    showLocations();
    int source, destination;
    if (!selectLocation("Enter source ID: ", source)) {
        return false;
    }
    if (!selectLocation("Enter destination ID: ", destination)) {
        return false;
    }
    findShortestPath(source, destination);
    return true;
}

// -------------------- Prim's algorithm --------------------------
// Grow a minimum spanning tree by choosing its cheapest new edge.
// Matrix implementation: O(V^2) time and O(V) auxiliary space.

NetworkResult prim(int root) {
    NetworkResult result;
    vector<int> key(TOTAL_LOCATIONS, INF);
    vector<int> parent(TOTAL_LOCATIONS, -1);
    vector<bool> inTree(TOTAL_LOCATIONS, false);
    key[root] = 0;

    for (int step = 0; step < TOTAL_LOCATIONS; ++step) {
        int current = findClosestNode(key, inTree);
        if (current == -1) {
            return result;
        }
        inTree[current] = true;
        if (parent[current] != -1) {
            result.edges.push_back({parent[current], current, key[current]});
            result.totalCable += key[current];
        }

        // Store the lightest edge joining each remaining vertex.
        for (int neighbor = 0; neighbor < TOTAL_LOCATIONS; ++neighbor) {
            int weight = campusMap[current][neighbor];
            if (weight > 0 && !inTree[neighbor] && weight < key[neighbor]) {
                key[neighbor] = weight;
                parent[neighbor] = current;
            }
        }
    }
    result.connected = result.edges.size() == TOTAL_LOCATIONS - 1;
    return result;
}

void designOptimumCableNetwork() {
    NetworkResult result = prim(0);
    printHeading("OPTIMAL CAMPUS CABLE NETWORK (MST)");
    if (!result.connected) {
        cout << "The campus graph is disconnected. No spanning tree exists.\n";
        return;
    }
    cout << left << setw(21) << "From" << setw(21) << "To"
         << "Distance\n";
    printLine('-');
    for (const NetworkEdge& edge : result.edges) {
        cout << left << setw(21) << locationNames[edge.from]
             << setw(21) << locationNames[edge.to]
             << edge.weight << " m\n";
    }
    printLine('-');
    cout << "Connected locations: " << TOTAL_LOCATIONS << '\n';
    cout << "Required connections: " << result.edges.size() << '\n';
    cout << "Total Fiber Cable Required: " << result.totalCable
         << " meters\n";
}

// -------------------- Quick Sort algorithm ----------------------
// Divide and conquer using the last item as the pivot.
// Average time: O(n log n); worst-case time: O(n^2).

int getPartition(vector<LocationInfo>& locations, int low, int high) {
    int pivot = locations[high].distance;
    int index = low - 1;
    for (int current = low; current < high; ++current) {
        if (locations[current].distance <= pivot) {
            ++index;
            swap(locations[index], locations[current]);
        }
    }
    swap(locations[index + 1], locations[high]);
    return index + 1;
}

void executeQuickSort(vector<LocationInfo>& locations, int low, int high) {
    if (low >= high) {
        return;
    }
    int pivot = getPartition(locations, low, high);
    executeQuickSort(locations, low, pivot - 1);
    executeQuickSort(locations, pivot + 1, high);
}

vector<LocationInfo> sortedLocations(int source) {
    ShortestPathResult result = dijkstra(source);
    vector<LocationInfo> locations;

    // Use reverse vertex order to produce an unsorted input list.
    // Actual distances come from Dijkstra, not a hardcoded list.
    for (int node = TOTAL_LOCATIONS - 1; node >= 0; --node) {
        if (node != source) {
            locations.push_back({locationNames[node], result.distance[node]});
        }
    }
    if (!locations.empty()) {
        executeQuickSort(locations, 0, static_cast<int>(locations.size()) - 1);
    }
    return locations;
}

void showSortedLocations(int source) {
    vector<LocationInfo> locations = sortedLocations(source);
    printHeading("LOCATIONS SORTED BY SHORTEST DISTANCE");
    cout << "Starting location: " << locationNames[source] << '\n';
    cout << left << setw(8) << "Rank" << setw(25) << "Location"
         << "Distance\n";
    printLine('-');
    int rank = 1;
    for (const LocationInfo& location : locations) {
        cout << left << setw(8) << rank++ << setw(25) << location.name
             << distanceText(location.distance) << '\n';
    }
}

// -------------------- Additional campus features ----------------

void showDirectConnections() {
    printHeading("DIRECT CAMPUS CONNECTIONS");
    int edges = 0;
    int total = 0;
    for (int from = 0; from < TOTAL_LOCATIONS; ++from) {
        for (int to = from + 1; to < TOTAL_LOCATIONS; ++to) {
            int weight = campusMap[from][to];
            if (weight > 0) {
                cout << locationNames[from] << " <-> " << locationNames[to]
                     << ": " << weight << " m\n";
                ++edges;
                total += weight;
            }
        }
    }
    printLine('-');
    cout << "Total direct connections: " << edges << '\n';
    cout << "Combined length of all direct connections: " << total << " m\n";
}

void showAdjacencyMatrix() {
    printHeading("CAMPUS ADJACENCY MATRIX (METERS)");
    cout << right << setw(6) << "ID";
    for (int node = 0; node < TOTAL_LOCATIONS; ++node) {
        cout << setw(7) << node;
    }
    cout << '\n';
    for (int row = 0; row < TOTAL_LOCATIONS; ++row) {
        cout << setw(6) << row;
        for (int col = 0; col < TOTAL_LOCATIONS; ++col) {
            cout << setw(7) << campusMap[row][col];
        }
        cout << '\n';
    }
    cout << left << "Zero indicates no direct edge (or the same location).\n";
    showLocations();
}

bool showAllDistances() {
    showLocations();
    int source;
    if (!selectLocation("Choose a starting location: ", source)) {
        return false;
    }
    ShortestPathResult result = dijkstra(source);
    printHeading("SHORTEST DISTANCES FROM " + locationNames[source]);
    for (int node = 0; node < TOTAL_LOCATIONS; ++node) {
        cout << left << setw(25) << locationNames[node]
             << distanceText(result.distance[node]) << '\n';
    }
    return true;
}

void showAlgorithmInformation() {
    printHeading("ALGORITHM INFORMATION");
    cout << "Dijkstra: Greedy shortest path, O(V^2) time.\n";
    cout << "Prim: Greedy minimum spanning tree, O(V^2) time.\n";
    cout << "Quick Sort: Divide and conquer, average O(n log n).\n";
    cout << "Quick Sort worst case: O(n^2).\n";
    cout << "V = vertices; n = number of items to sort.\n";
    cout << "The graph uses positive weights and undirected edges.\n";
    cout << "Distances are simulated for academic demonstration.\n";
}

// -------------------- Main program ------------------------------

void showMenu() {
    printHeading("EAST WEST UNIVERSITY NAVIGATOR");
    cout << "1. Find shortest path (Dijkstra)\n";
    cout << "2. Plan optimal cable network (Prim)\n";
    cout << "3. Sort locations from Main Gate (Quick Sort)\n";
    cout << "4. Show all shortest distances from a selected location\n";
    cout << "5. Show direct campus connections\n";
    cout << "6. Display adjacency matrix\n";
    cout << "7. Show algorithm information\n";
    cout << "8. Exit system\n";
    printLine('-');
}

// Run a simple consistency check on the simulated graph.
bool validateCampusMap() {
    for (int i = 0; i < TOTAL_LOCATIONS; ++i) {
        if (campusMap[i][i] != 0) {
            return false;
        }
        for (int j = i + 1; j < TOTAL_LOCATIONS; ++j) {
            if (campusMap[i][j] < 0) {
                return false;
            }
            if (campusMap[i][j] != campusMap[j][i]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    if (!validateCampusMap()) {
        cerr << "Invalid campus graph.\n";
        return 1;
    }
    bool running = true;
    while (running) {
        showMenu();
        int choice;
        if (!readInteger("Enter your choice (1-8): ", 1, 8, choice)) {
            break;
        }
        switch (choice) {
            case 1:
                running = shortestPathMenu();
                break;
            case 2:
                designOptimumCableNetwork();
                break;
            case 3:
                showSortedLocations(0);
                break;
            case 4:
                running = showAllDistances();
                break;
            case 5:
                showDirectConnections();
                break;
            case 6:
                showAdjacencyMatrix();
                break;
            case 7:
                showAlgorithmInformation();
                break;
            case 8:
                running = false;
                break;
        }
    }
    cout << "\nExiting system. Thank you!\n";
    return 0;
}

// -------------------- Testing and usage notes -------------------
// Input 1, 0, 6: shortest path from Main Gate to Auditorium.
// Input 2: display the minimum spanning tree and total cable.
// Input 3: rank the six other locations by shortest distance.
// Input 4: choose any source and view its shortest distances.
// Input 5: list each undirected connection exactly once.
// Input 6: inspect the original graph matrix and vertex IDs.
// Input 7: review the algorithm approaches and complexities.
// Input 8: terminate the program normally.
// A source equal to its destination has distance zero.
// The parent vector reconstructs the shortest path backward.
// A spanning tree of seven connected vertices has six edges.
// Cable optimization minimizes distance, not actual installation cost.
// The program uses only the C++ standard library.
// No database, internet connection or external API is required.
