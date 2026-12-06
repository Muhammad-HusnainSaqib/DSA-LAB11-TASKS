#include <iostream>
using namespace std;

const int MAX_STEPS = 50;
char names[MAX_STEPS][40];
int durationHours[MAX_STEPS];
int dependency[MAX_STEPS][MAX_STEPS];
int earliestStart[MAX_STEPS], earliestFinish[MAX_STEPS];
int criticalParent[MAX_STEPS], order[MAX_STEPS];
int stepCount;

int main() {
    cout << "Number of production steps: ";
    cin >> stepCount;
    if (stepCount < 1 || stepCount > MAX_STEPS) return 0;

    int i = 0;
    while (i < stepCount) {
        cout << "Step " << i << " name and duration in hours: ";
        cin >> names[i] >> durationHours[i];
        earliestStart[i] = earliestFinish[i] = 0;
        criticalParent[i] = -1;
        i++;
    }

    int dependencyCount, before, after;
    cout << "Number of dependencies: ";
    cin >> dependencyCount;
    while (dependencyCount--) {
        cout << "Enter prerequisite and dependent step indexes: ";
        cin >> before >> after;
        if (before >= 0 && before < stepCount && after >= 0 && after < stepCount)
            dependency[before][after] = 1;
    }

    int indegree[MAX_STEPS] = {0};
    i = 0;
    while (i < stepCount) {
        int j = 0;
        while (j < stepCount) {
            if (dependency[i][j]) indegree[j]++;
            j++;
        }
        i++;
    }

    int q[MAX_STEPS], front = 0, rear = 0, used = 0;
    i = 0;
    while (i < stepCount) { if (indegree[i] == 0) q[rear++] = i; i++; }

    while (front < rear) {
        int current = q[front++];
        order[used++] = current;
        earliestFinish[current] = earliestStart[current] + durationHours[current];

        int next = 0;
        while (next < stepCount) {
            if (dependency[current][next]) {
                if (earliestFinish[current] > earliestStart[next]) {
                    earliestStart[next] = earliestFinish[current];
                    criticalParent[next] = current;
                }
                indegree[next]--;
                if (indegree[next] == 0) q[rear++] = next;
            }
            next++;
        }
    }

    if (used != stepCount) {
        cout << "Invalid production plan: dependencies contain a cycle.\n";
        return 0;
    }

    int last = 0, totalHours = 0;
    i = 0;
    while (i < stepCount) {
        if (earliestFinish[i] > totalHours) { totalHours = earliestFinish[i]; last = i; }
        i++;
    }

    cout << "\nValid production order: ";
    i = 0;
    while (i < used) cout << names[order[i++]] << " ";
    cout << "\n\nStep\tStart\tFinish\n";
    i = 0;
    while (i < stepCount) {
        cout << names[i] << "\t" << earliestStart[i] << "\t"
             << earliestFinish[i] << endl;
        i++;
    }

    int path[MAX_STEPS], pathLength = 0;
    int current = last;
    while (current != -1) {
        path[pathLength++] = current;
        current = criticalParent[current];
    }
    cout << "Minimum build time: " << totalHours << " hours\nCritical path: ";
    while (pathLength > 0) {
        cout << names[path[--pathLength]];
        if (pathLength > 0) cout << " -> ";
    }
    cout << endl;
    return 0;
}

