#include <iostream>
using namespace std;

const int MAX_AREAS = 30;
const int INF = 1000000000;
char areaName[MAX_AREAS][40];
int roadTime[MAX_AREAS][MAX_AREAS];
int areaCount;

int findArea(const char* name) {
    int i = 0;
    while (i < areaCount) {
        int j = 0;
        while (areaName[i][j] == name[j] && areaName[i][j] != '\0') j++;
        if (areaName[i][j] == '\0' && name[j] == '\0') return i;
        i++;
    }
    return -1;
}

void dijkstra(int source, int distance[], int parent[]) {
    int done[MAX_AREAS] = {0};
    int i = 0;
    while (i < areaCount) { distance[i] = INF; parent[i] = -1; i++; }
    distance[source] = 0;

    int count = 0;
    while (count < areaCount) {
        int current = -1, best = INF;
        i = 0;
        while (i < areaCount) {
            if (!done[i] && distance[i] < best) { current = i; best = distance[i]; }
            i++;
        }
        if (current == -1) break;
        done[current] = 1;
        count++;

        int next = 0;
        while (next < areaCount) {
            if (!done[next] && roadTime[current][next] > 0 &&
                distance[current] + roadTime[current][next] < distance[next]) {
                distance[next] = distance[current] + roadTime[current][next];
                parent[next] = current;
            }
            next++;
        }
    }
}

int makePath(int source, int destination, int parent[], int path[]) {
    int length = 0, current = destination;
    while (current != -1) {
        path[length++] = current;
        if (current == source) break;
        current = parent[current];
    }
    if (path[length - 1] != source) return 0;
    int i = 0;
    while (i < length / 2) {
        int temp = path[i];
        path[i] = path[length - 1 - i];
        path[length - 1 - i] = temp;
        i++;
    }
    return length;
}

void printPath(int path[], int length) {
    int i = 0;
    while (i < length) {
        cout << areaName[path[i++]];
        if (i < length) cout << " -> ";
    }
}

int main() {
    cout << "Number of city areas (maximum " << MAX_AREAS << "): ";
    cin >> areaCount;
    if (areaCount < 1 || areaCount > MAX_AREAS) return 0;

    int i = 0;
    while (i < areaCount) { cout << "Area " << i << " name: "; cin >> areaName[i++]; }
    int roads, a, b, minutes;
    cout << "Number of two-way roads: ";
    cin >> roads;
    while (roads--) {
        cout << "From index, to index, travel minutes: ";
        cin >> a >> b >> minutes;
        if (a >= 0 && a < areaCount && b >= 0 && b < areaCount && a != b && minutes > 0)
            roadTime[a][b] = roadTime[b][a] = minutes;
    }

    char restaurantName[40], customerName[40];
    cout << "Restaurant and customer area names: ";
    cin >> restaurantName >> customerName;
    int restaurant = findArea(restaurantName), customer = findArea(customerName);
    if (restaurant < 0 || customer < 0) { cout << "Unknown area name.\n"; return 0; }

    int distance[MAX_AREAS], parent[MAX_AREAS], path[MAX_AREAS];
    dijkstra(restaurant, distance, parent);
    int originalRouteTime = distance[customer];
    if (distance[customer] == INF) cout << "Delivery not possible to this area.\n";
    else {
        int length = makePath(restaurant, customer, parent, path);
        cout << "Fastest delivery route: "; printPath(path, length);
        cout << " (" << distance[customer] << " minutes)\n";
    }

    int riders[3];
    cout << "Enter the three rider starting area indexes: ";
    cin >> riders[0] >> riders[1] >> riders[2];
    int bestRider = -1, bestTime = INF;
    int riderDistance[MAX_AREAS], riderParent[MAX_AREAS];
    int r = 0;
    while (r < 3) {
        if (riders[r] >= 0 && riders[r] < areaCount) {
            dijkstra(riders[r], riderDistance, riderParent);
            if (riderDistance[restaurant] < bestTime) {
                bestTime = riderDistance[restaurant];
                bestRider = riders[r];
            }
        }
        r++;
    }
    if (bestRider < 0 || bestTime == INF || distance[customer] == INF) {
        cout << "No rider can complete the trip.\n";
    } else {
        dijkstra(bestRider, riderDistance, riderParent);
        int riderPath[MAX_AREAS], riderLength = makePath(bestRider, restaurant, riderParent, riderPath);
        cout << "Fastest rider trip: "; printPath(riderPath, riderLength);
        int restaurantPath[MAX_AREAS], restaurantLength = makePath(restaurant, customer, parent, restaurantPath);
        int j = 1;
        while (j < restaurantLength) cout << " -> " << areaName[restaurantPath[j++]];
        cout << " (" << bestTime + distance[customer] << " minutes)\n";
    }

    int x, y, action;
    cout << "Rush-hour road indexes to change: ";
    cin >> x >> y;
    if (x < 0 || x >= areaCount || y < 0 || y >= areaCount || roadTime[x][y] <= 0) {
        cout << "Invalid or missing road; rush-hour update skipped.\n";
        return 0;
    }
    cout << "Enter 1 to double its time or 2 to block it: ";
    cin >> action;
    if (action == 1) roadTime[x][y] *= 2;
    else if (action == 2) roadTime[x][y] = roadTime[y][x] = 0;
    else { cout << "Invalid update.\n"; return 0; }

    dijkstra(restaurant, distance, parent);
    if (distance[customer] == INF) cout << "Delivery not possible to this area after the update.\n";
    else {
        int length = makePath(restaurant, customer, parent, path);
        cout << "Rush-hour route: "; printPath(path, length);
        cout << " (" << distance[customer] << " minutes). ";
        if (originalRouteTime == INF)
            cout << "The customer is now reachable." << endl;
        else
            cout << distance[customer] - originalRouteTime << " minutes added." << endl;
    }
    return 0;
}

