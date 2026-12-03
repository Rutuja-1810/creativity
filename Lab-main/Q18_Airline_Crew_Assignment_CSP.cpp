#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int M = 9;

string flights[N] = {
    "Flight 1", "Flight 2",
    "Flight 3", "Flight 4"
};

string crew[6] = {
    "Pilot 1", "Pilot 2", "Pilot 3",
    "Cabin 1", "Cabin 2", "Cabin 3"
};

int startTime[N] = {8, 9, 12, 14};
int endTime[N] = {11, 12, 14, 17};

// Qualification and availability for each flight
int qualified[6][N] = {
    {1, 1, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 0},
    {0, 1, 1, 1}
};

int available[6][N] = {
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1},
    {1, 1, 1, 1}
};

int maxDuty[6] = {8, 8, 8, 8, 8, 8};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Decode crew combination
    int pilot = value / 3;
    int cabin = value % 3 + 3;

    // Check qualification
    if (!qualified[pilot][index] ||
        !qualified[cabin][index])
        return false;

    // Check availability
    if (!available[pilot][index] ||
        !available[cabin][index])
        return false;

    int pilotDuty = endTime[index] - startTime[index];
    int cabinDuty = pilotDuty;

    for (int i = 0; i < index; i++)
    {
        int oldPilot = assignment[i] / 3;
        int oldCabin = assignment[i] % 3 + 3;

        // Check overlapping flights
        bool overlap =
            startTime[index] < endTime[i] &&
            startTime[i] < endTime[index];

        if (overlap &&
            (pilot == oldPilot || cabin == oldCabin))
            return false;

        // Calculate total duty hours
        int duration = endTime[i] - startTime[i];

        if (pilot == oldPilot)
            pilotDuty += duration;

        if (cabin == oldCabin)
            cabinDuty += duration;
    }

    // Check maximum duty hours
    if (pilotDuty > maxDuty[pilot] ||
        cabinDuty > maxDuty[cabin])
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
    cout << "--- Airline Crew Assignment ---\n";

    for (int i = 0; i < N; i++)
    {
        int pilot = assignment[i] / 3;
        int cabin = assignment[i] % 3 + 3;

        cout << flights[i]
             << " (" << startTime[i]
             << "-" << endTime[i] << ")"
             << " -> " << crew[pilot]
             << ", " << crew[cabin] << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid crew assignment!\n";

    return 0;
}