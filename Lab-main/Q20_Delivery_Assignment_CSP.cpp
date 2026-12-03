#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int M = 5;

string locations[N] = {
    "L1", "L2", "L3", "L4", "L5",
    "L6", "L7", "L8", "L9", "L10"
};

// Package weight at each location
int demand[N] = {
    10, 20, 15, 25, 10,
    30, 20, 15, 25, 10
};

// Vehicle carrying capacity
int capacity[M] = {
    50, 50, 60, 40, 50
};

// Vehicle operating time
int vehicleStart[M] = {8, 8, 9, 8, 10};
int vehicleEnd[M] = {17, 14, 18, 12, 18};

// Delivery time restrictions
int deliveryStart[N] = {
    9, 10, 11, 12, 13,
    14, 15, 10, 11, 16
};

int deliveryEnd[N] = {
    10, 11, 12, 13, 14,
    15, 16, 11, 12, 17
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int totalLoad = demand[index];

    // Check delivery time restriction
    if (deliveryStart[index] < vehicleStart[value] ||
        deliveryEnd[index] > vehicleEnd[value])
        return false;

    // Check previously assigned deliveries
    for (int i = 0; i < index; i++)
    {
        if (assignment[i] == value)
        {
            totalLoad += demand[i];

            // Check overlapping delivery times
            bool overlap =
                deliveryStart[index] < deliveryEnd[i] &&
                deliveryStart[i] < deliveryEnd[index];

            if (overlap)
                return false;
        }
    }

    // Check vehicle capacity
    if (totalLoad > capacity[value])
        return false;

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < M; value++)
    {
        if (isSafe(index, value))
        {
            assignment[index] = value;

            if (solve(index + 1))
                return true;

            // Backtracking
            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- Delivery Assignment ---\n";

    int load[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cout << locations[i]
             << " -> Vehicle "
             << assignment[i] + 1
             << " | Load: " << demand[i]
             << " | Time: " << deliveryStart[i]
             << "-" << deliveryEnd[i]
             << endl;

        load[assignment[i]] += demand[i];
    }

    cout << "\n--- Vehicle Capacity ---\n";

    for (int i = 0; i < M; i++)
    {
        cout << "Vehicle " << i + 1
             << ": " << load[i]
             << "/" << capacity[i] << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid delivery assignment!\n";

    return 0;
}