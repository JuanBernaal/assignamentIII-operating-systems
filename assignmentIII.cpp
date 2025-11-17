#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int NUM_CYLINDERS = 5000;
const int NUM_REQUESTS  = 1000;

long long fcfs(const vector<int> &requests, int initialHead) {
    long long totalMovement = 0;
    int currentHead = initialHead;

    for (int i = 0; i < (int)requests.size(); i++) {
        totalMovement += abs(currentHead - requests[i]);
        currentHead = requests[i];
    }

    return totalMovement;
}

long long scan(const vector<int> &requests, int initialHead) {
    long long totalMovement = 0;
    int currentHead = initialHead;

    vector<int> left;   // cylinders < initialHead
    vector<int> right;  // cylinders >= initialHead

    for (int i = 0; i < (int)requests.size(); i++) {
        if (requests[i] < initialHead) {
            left.push_back(requests[i]);
        } else {
            right.push_back(requests[i]);
        }
    }

    sort(right.begin(), right.end());            // ascending
    sort(left.begin(), left.end(), greater<int>()); // descending

    // We assume the head initially moves "upward" (to larger cylinders)

    // Service right side first
    for (int i = 0; i < (int)right.size(); i++) {
        totalMovement += abs(currentHead - right[i]);
        currentHead = right[i];
    }

    // Then reverse direction and service left side
    for (int i = 0; i < (int)left.size(); i++) {
        totalMovement += abs(currentHead - left[i]);
        currentHead = left[i];
    }

    return totalMovement;
}

long long cScan(const vector<int> &requests, int initialHead) {
    long long totalMovement = 0;
    int currentHead = initialHead;

    vector<int> left;   // cylinders < initialHead
    vector<int> right;  // cylinders >= initialHead

    for (int i = 0; i < (int)requests.size(); i++) {
        if (requests[i] < initialHead) {
            left.push_back(requests[i]);
        } else {
            right.push_back(requests[i]);
        }
    }

    sort(right.begin(), right.end()); // ascending
    sort(left.begin(), left.end());   // ascending

    // Head moves only "upward" (towards larger cylinders)

    // Service right side
    for (int i = 0; i < (int)right.size(); i++) {
        totalMovement += abs(currentHead - right[i]);
        currentHead = right[i];
    }

    // Go to the last cylinder if there were requests on the right
    if (!right.empty()) {
        if (currentHead != NUM_CYLINDERS - 1) {
            totalMovement += (NUM_CYLINDERS - 1 - currentHead);
            currentHead = NUM_CYLINDERS - 1;
        }
    } else {
        // No request on the right, still move to the end
        totalMovement += (NUM_CYLINDERS - 1 - currentHead);
        currentHead = NUM_CYLINDERS - 1;
    }

    // Circular jump from last cylinder to 0
    totalMovement += (NUM_CYLINDERS - 1);
    currentHead = 0;

    // Service left side from 0 upwards
    for (int i = 0; i < (int)left.size(); i++) {
        totalMovement += abs(currentHead - left[i]);
        currentHead = left[i];
    }

    return totalMovement;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <initial_head_position>\n";
        return 1;
    }

    int initialHead = atoi(argv[1]);
    if (initialHead < 0 || initialHead >= NUM_CYLINDERS) {
        cerr << "Error: initial head must be between 0 and "
             << NUM_CYLINDERS - 1 << ".\n";
        return 1;
    }

    // Generate random requests in [0, 4999]
    srand(static_cast<unsigned>(time(nullptr)));

    vector<int> requests;
    requests.reserve(NUM_REQUESTS);

    for (int i = 0; i < NUM_REQUESTS; i++) {
        int cylinder = rand() % NUM_CYLINDERS;
        requests.push_back(cylinder);
    }

    long long movementFcfs  = fcfs(requests, initialHead);
    long long movementScan  = scan(requests, initialHead);
    long long movementCscan = cScan(requests, initialHead);

    cout << "Initial head position: " << initialHead << "\n";
    cout << "Total head movement (FCFS):  " << movementFcfs  << " cylinders\n";
    cout << "Total head movement (SCAN):  " << movementScan  << " cylinders\n";
    cout << "Total head movement (C-SCAN): " << movementCscan << " cylinders\n";

    return 0;
}
