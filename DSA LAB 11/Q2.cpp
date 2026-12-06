#include <iostream>
using namespace std;

const int MAX_JUNCTIONS = 50;
int junctionCount;
int oldPipe[MAX_JUNCTIONS][MAX_JUNCTIONS];
int oneWayPipe[MAX_JUNCTIONS][MAX_JUNCTIONS];
int visited[MAX_JUNCTIONS], parentNode[MAX_JUNCTIONS];
int state[MAX_JUNCTIONS], stackNodes[MAX_JUNCTIONS], stackPosition[MAX_JUNCTIONS];
int cycleFrom, cycleTo, stackTop;

bool oldDfs(int current, int parent) {
    visited[current] = 1;
    parentNode[current] = parent;
    int next = 0;
    while (next < junctionCount) {
        if (oldPipe[current][next]) {
            if (!visited[next]) {
                if (oldDfs(next, current)) return true;
            } else if (next != parent) {
                cycleFrom = next;
                cycleTo = current;
                return true;
            }
        }
        next++;
    }
    return false;
}

bool findOldCycle() {
    int i = 0;
    while (i < junctionCount) { visited[i] = 0; parentNode[i] = -1; i++; }
    i = 0;
    while (i < junctionCount) {
        if (!visited[i] && oldDfs(i, -1)) return true;
        i++;
    }
    return false;
}

void printOldCycle() {
    int path[MAX_JUNCTIONS], length = 0, current = cycleTo;
    while (current != cycleFrom && current != -1) {
        path[length++] = current;
        current = parentNode[current];
    }
    cout << cycleFrom;
    while (length > 0) cout << " -> " << path[--length];
    cout << " -> " << cycleFrom;
}

bool directedDfs(int current) {
    state[current] = 1;
    stackPosition[current] = stackTop;
    stackNodes[stackTop++] = current;

    int next = 0;
    while (next < junctionCount) {
        if (oneWayPipe[current][next]) {
            if (state[next] == 0) {
                if (directedDfs(next)) return true;
            } else if (state[next] == 1) {
                cycleFrom = next;
                cycleTo = current;
                return true;
            }
        }
        next++;
    }

    stackTop--;
    state[current] = 2;
    stackPosition[current] = -1;
    return false;
}

bool findDirectedCycle() {
    int i = 0;
    while (i < junctionCount) {
        state[i] = 0;
        stackPosition[i] = -1;
        i++;
    }
    stackTop = 0;
    i = 0;
    while (i < junctionCount) {
        if (state[i] == 0 && directedDfs(i)) return true;
        i++;
    }
    return false;
}

void printDirectedCycle() {
    int i = stackPosition[cycleFrom];
    cout << stackNodes[i++];
    while (i < stackTop) cout << " -> " << stackNodes[i++];
    cout << " -> " << cycleFrom;
}

int main() {
    cout << "Number of junctions (maximum " << MAX_JUNCTIONS << "): ";
    cin >> junctionCount;
    if (junctionCount < 1 || junctionCount > MAX_JUNCTIONS) return 0;

    int edgeCount, a, b, removed = 0;
    cout << "Number of old two-way pipes: ";
    cin >> edgeCount;
    while (edgeCount--) {
        cin >> a >> b;
        if (a >= 0 && a < junctionCount && b >= 0 && b < junctionCount && a != b)
            oldPipe[a][b] = oldPipe[b][a] = 1;
    }

    cout << "Number of new one-way pipes: ";
    cin >> edgeCount;
    while (edgeCount--) {
        cin >> a >> b;
        if (a >= 0 && a < junctionCount && b >= 0 && b < junctionCount)
            oneWayPipe[a][b] = 1;
    }

    cout << "\nChecking old network:\n";
    while (findOldCycle()) {
        cout << "Loop found: ";
        printOldCycle();
        cout << ". Remove pipe " << cycleTo << " - " << cycleFrom << endl;
        oldPipe[cycleTo][cycleFrom] = oldPipe[cycleFrom][cycleTo] = 0;
        removed++;
    }

    cout << "Checking new network:\n";
    while (findDirectedCycle()) {
        cout << "Loop found: ";
        printDirectedCycle();
        cout << ". Remove pipe " << cycleTo << " -> " << cycleFrom << endl;
        oneWayPipe[cycleTo][cycleFrom] = 0;
        removed++;
    }

    cout << "Network is safe\nPipes removed: " << removed << endl;
    return 0;
}

