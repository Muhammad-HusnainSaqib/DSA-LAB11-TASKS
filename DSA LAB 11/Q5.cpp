#include <iostream>
using namespace std;

const int MAX_VILLAGES = 50;
const int MAX_COST = 1000000000;
char village[MAX_VILLAGES][40];
int cable[MAX_VILLAGES][MAX_VILLAGES];
int villageCount;

struct Edge {
    int from;
    int to;
    int cost;
};

Edge edges[MAX_VILLAGES * MAX_VILLAGES];
int edgeCount = 0;

int findSet(int parent[], int item) {
    while (parent[item] != item) {
        parent[item] = parent[parent[item]];
        item = parent[item];
    }
    return item;
}

bool joinSets(int parent[], int a, int b) {
    int rootA = findSet(parent, a);
    int rootB = findSet(parent, b);
    if (rootA == rootB) return false;
    parent[rootB] = rootA;
    return true;
}

void sortEdges() {
    int i = 0;
    while (i < edgeCount) {
        int smallest = i;
        int j = i + 1;
        while (j < edgeCount) {
            if (edges[j].cost < edges[smallest].cost) smallest = j;
            j++;
        }
        if (smallest != i) {
            Edge temp = edges[i];
            edges[i] = edges[smallest];
            edges[smallest] = temp;
        }
        i++;
    }
}

int kruskal() {
    int parent[MAX_VILLAGES];
    int i = 0, total = 0;
    while (i < villageCount) { parent[i] = i; i++; }
    sortEdges();

    cout << "\nKruskal selected links:\n";
    i = 0;
    while (i < edgeCount) {
        if (joinSets(parent, edges[i].from, edges[i].to)) {
            total += edges[i].cost;
            if (edges[i].cost == 0)
                cout << village[edges[i].from] << " - " << village[edges[i].to] << " (old cable, free)\n";
            else
                cout << village[edges[i].from] << " - " << village[edges[i].to]
                     << " costs " << edges[i].cost << " lakh\n";
        }
        i++;
    }
    cout << "Kruskal extra cost: " << total << " lakh\n";
    return total;
}

int prim() {
    int key[MAX_VILLAGES], parent[MAX_VILLAGES], used[MAX_VILLAGES] = {0};
    int total = 0, included = 0;
    int i = 0;
    while (i < villageCount) { key[i] = MAX_COST; parent[i] = -1; i++; }

    cout << "\nPrim selected links:\n";
    while (included < villageCount) {
        int current = -1, best = MAX_COST;
        i = 0;
        while (i < villageCount) {
            if (!used[i] && key[i] < best) { current = i; best = key[i]; }
            i++;
        }

        // Starting another component makes Prim produce a minimum spanning forest.
        if (current == -1) {
            i = 0;
            while (i < villageCount && used[i]) i++;
            if (i == villageCount) break;
            current = i;
        }

        used[current] = 1;
        included++;
        if (parent[current] != -1) {
            total += cable[current][parent[current]];
            if (cable[current][parent[current]] == 0)
                cout << village[parent[current]] << " - " << village[current] << " (old cable, free)\n";
            else
                cout << village[parent[current]] << " - " << village[current]
                     << " costs " << cable[current][parent[current]] << " lakh\n";
        }

        int next = 0;
        while (next < villageCount) {
            if (!used[next] && cable[current][next] >= 0 && cable[current][next] < key[next]) {
                key[next] = cable[current][next];
                parent[next] = current;
            }
            next++;
        }
    }
    cout << "Prim extra cost: " << total << " lakh\n";
    return total;
}

void markReachable(int current, int visited[]) {
    visited[current] = 1;
    int next = 0;
    while (next < villageCount) {
        if (cable[current][next] >= 0 && !visited[next]) markReachable(next, visited);
        next++;
    }
}

void connectWithinBudget(int budget) {
    int connected[MAX_VILLAGES] = {0};
    connected[0] = 1;
    int count = 1, spent = 0;

    while (true) {
        int to = -1, cheapest = MAX_COST;
        int i = 0;
        while (i < villageCount) {
            if (connected[i]) {
                int j = 0;
                while (j < villageCount) {
                    if (!connected[j] && cable[i][j] >= 0 && cable[i][j] < cheapest) {
                        to = j;
                        cheapest = cable[i][j];
                    }
                    j++;
                }
            }
            i++;
        }
        if (to == -1 || spent + cheapest > budget) break;
        connected[to] = 1;
        count++;
        spent += cheapest;
    }

    cout << "With the budget, " << count << " village(s) can be connected from "
         << village[0] << " for " << spent << " lakh: ";
    int i = 0;
    while (i < villageCount) { if (connected[i]) cout << village[i] << " "; i++; }
    cout << endl;
}

int main() {
    cout << "Number of villages (maximum " << MAX_VILLAGES << "): ";
    cin >> villageCount;
    if (villageCount < 1 || villageCount > MAX_VILLAGES) return 0;

    int i = 0;
    while (i < villageCount) {
        cout << "Village " << i << " name: ";
        cin >> village[i++];
    }

    int j = 0;
    while (j < villageCount) {
        i = 0;
        while (i < villageCount) {
            cable[j][i] = -1;
            i++;
        }
        j++;
    }

    int possibleLinks, a, b, cost;
    cout << "Number of possible cable links: ";
    cin >> possibleLinks;
    while (possibleLinks--) {
        cout << "Enter endpoint indexes and cost (lakh): ";
        cin >> a >> b >> cost;
        if (a >= 0 && a < villageCount && b >= 0 && b < villageCount && a != b && cost >= 0)
            cable[a][b] = cable[b][a] = cost;
    }

    int oldLinks;
    cout << "Number of links that already have old cable: ";
    cin >> oldLinks;
    while (oldLinks--) {
        cout << "Enter old-link endpoint indexes: ";
        cin >> a >> b;
        if (a >= 0 && a < villageCount && b >= 0 && b < villageCount && a != b)
            cable[a][b] = cable[b][a] = 0;
    }

    edgeCount = 0;
    i = 0;
    while (i < villageCount) {
        j = i + 1;
        while (j < villageCount) {
            if (cable[i][j] >= 0) {
                edges[edgeCount].from = i;
                edges[edgeCount].to = j;
                edges[edgeCount].cost = cable[i][j];
                edgeCount++;
            }
            j++;
        }
        i++;
    }

    int budget;
    cout << "Budget in lakh: ";
    cin >> budget;
    int kruskalTotal = kruskal();
    int primTotal = prim();
    cout << "Totals match: " << (kruskalTotal == primTotal ? "Yes" : "No") << endl;

    if (kruskalTotal > budget) connectWithinBudget(budget);

    int visited[MAX_VILLAGES] = {0};
    markReachable(0, visited);
    bool anyUnreachable = false;
    i = 0;
    while (i < villageCount) {
        if (!visited[i]) {
            if (!anyUnreachable) cout << "Cannot be connected to " << village[0] << ": ";
            cout << village[i] << " ";
            anyUnreachable = true;
        }
        i++;
    }
    if (anyUnreachable) cout << endl;
    else cout << "Every village is connected in the available cable network.\n";
    return 0;
}

