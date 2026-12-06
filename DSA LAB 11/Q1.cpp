#include <iostream>
using namespace std;

const int MAX_BUILDINGS = 30;

struct AdjNode {
    int building;
    AdjNode* next;
    AdjNode(int b) : building(b), next(0) {}
};

char names[MAX_BUILDINGS][40];
int roads[MAX_BUILDINGS][MAX_BUILDINGS];
AdjNode* adjacency[MAX_BUILDINGS];
int buildingCount;

void clearList(AdjNode*& head) {
    while (head != 0) {
        AdjNode* old = head;
        head = head->next;
        delete old;
    }
}

void rebuildAdjacencyList() {
    int i = 0;
    while (i < buildingCount) {
        clearList(adjacency[i]);
        int j = buildingCount - 1;
        while (j >= 0) {
            if (roads[i][j]) {
                AdjNode* item = new AdjNode(j);
                item->next = adjacency[i];
                adjacency[i] = item;
            }
            j--;
        }
        i++;
    }
}

int findBuilding(const char* name) {
    int i = 0;
    while (i < buildingCount) {
        int j = 0;
        while (names[i][j] == name[j] && names[i][j] != '\0') j++;
        if (names[i][j] == '\0' && name[j] == '\0') return i;
        i++;
    }
    return -1;
}

void showMap() {
    cout << "\nAdjacency matrix (1 means walkway):\n   ";
    int i = 0;
    while (i < buildingCount) { cout << i << " "; i++; }
    cout << endl;
    i = 0;
    while (i < buildingCount) {
        cout << i << ": ";
        int j = 0;
        while (j < buildingCount) { cout << roads[i][j] << " "; j++; }
        cout << "  " << names[i] << endl;
        i++;
    }

    cout << "Adjacency list:\n";
    i = 0;
    while (i < buildingCount) {
        cout << names[i] << ": ";
        AdjNode* current = adjacency[i];
        while (current != 0) {
            cout << names[current->building] << " ";
            current = current->next;
        }
        cout << endl;
        i++;
    }
}

void printRoute(int start, int destination) {
    int parent[MAX_BUILDINGS], visited[MAX_BUILDINGS] = {0};
    int q[MAX_BUILDINGS], front = 0, rear = 0;
    int i = 0;
    while (i < buildingCount) { parent[i] = -1; i++; }

    visited[start] = 1;
    q[rear++] = start;
    while (front < rear && !visited[destination]) {
        int current = q[front++];
        AdjNode* next = adjacency[current];
        while (next != 0) {
            int v = next->building;
            if (!visited[v]) {
                visited[v] = 1;
                parent[v] = current;
                q[rear++] = v;
            }
            next = next->next;
        }
    }

    if (!visited[destination]) {
        cout << "No route exists.\n";
        return;
    }

    int path[MAX_BUILDINGS], length = 0, current = destination;
    while (current != -1) {
        path[length++] = current;
        current = parent[current];
    }
    cout << "Shortest route: ";
    while (length > 0) {
        cout << names[path[--length]];
        if (length > 0) cout << " -> ";
    }
    cout << endl;
}

void printLevelsFromGate() {
    int distance[MAX_BUILDINGS], q[MAX_BUILDINGS];
    int i = 0;
    while (i < buildingCount) { distance[i] = -1; i++; }
    int front = 0, rear = 0;
    distance[0] = 0;
    q[rear++] = 0;
    while (front < rear) {
        int current = q[front++];
        AdjNode* next = adjacency[current];
        while (next != 0) {
            int v = next->building;
            if (distance[v] == -1) {
                distance[v] = distance[current] + 1;
                q[rear++] = v;
            }
            next = next->next;
        }
    }
    int level = 1;
    while (level <= 3) {
        cout << level << " walkway(s) away: ";
        i = 0;
        bool found = false;
        while (i < buildingCount) {
            if (distance[i] == level) { cout << names[i] << " "; found = true; }
            i++;
        }
        if (!found) cout << "None";
        cout << endl;
        level++;
    }
}

void depthFirst(int current, int visited[]) {
    visited[current] = 1;
    AdjNode* next = adjacency[current];
    while (next != 0) {
        if (!visited[next->building]) depthFirst(next->building, visited);
        next = next->next;
    }
}

void warnUnreachable() {
    int visited[MAX_BUILDINGS] = {0};
    depthFirst(0, visited);
    bool any = false;
    int i = 0;
    while (i < buildingCount) {
        if (!visited[i]) {
            if (!any) cout << "Warning: unreachable building(s): ";
            cout << names[i] << " ";
            any = true;
        }
        i++;
    }
    if (!any) cout << "All buildings remain reachable from the main gate.";
    cout << endl;
}

int main() {
    cout << "Number of buildings (maximum " << MAX_BUILDINGS << "): ";
    cin >> buildingCount;
    if (buildingCount < 1 || buildingCount > MAX_BUILDINGS) return 0;

    int i = 0;
    while (i < buildingCount) {
        cout << "Building " << i << " name: ";
        cin >> names[i];
        adjacency[i] = 0;
        i++;
    }
    int edgeCount, a, b;
    cout << "Number of initial two-way walkways: ";
    cin >> edgeCount;
    while (edgeCount--) {
        cout << "Enter endpoint indexes: ";
        cin >> a >> b;
        if (a >= 0 && a < buildingCount && b >= 0 && b < buildingCount && a != b)
            roads[a][b] = roads[b][a] = 1;
    }
    rebuildAdjacencyList();
    printLevelsFromGate();

    int choice;
    do {
        cout << "\n1 Add walkway  2 Close walkway  3 Show map"
             << "  4 Find route  5 Exit\nChoice: ";
        cin >> choice;
        if (choice == 1 || choice == 2) {
            cout << "Enter endpoint indexes: ";
            cin >> a >> b;
            if (a < 0 || a >= buildingCount || b < 0 || b >= buildingCount || a == b) {
                cout << "Invalid building indexes.\n";
            } else {
                roads[a][b] = roads[b][a] = (choice == 1 ? 1 : 0);
                rebuildAdjacencyList();
                printLevelsFromGate();
                if (choice == 2) warnUnreachable();
            }
        } else if (choice == 3) {
            showMap();
        } else if (choice == 4) {
            char fromName[40], toName[40];
            cout << "Start and destination building names: ";
            cin >> fromName >> toName;
            int from = findBuilding(fromName), to = findBuilding(toName);
            if (from < 0 || to < 0) cout << "Unknown building name.\n";
            else printRoute(from, to);
        }
    } while (choice != 5);
    return 0;
}

