#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 15;

string operations[N] = {
    "Job 1 - Operation 1",
    "Job 1 - Operation 2",
    "Job 2 - Operation 1",
    "Job 2 - Operation 2",
    "Job 3 - Operation 1",
    "Job 3 - Operation 2"
};

// Machine required by each operation
int machine[N] = {0, 1, 0, 2, 1, 2};

// Processing time
int duration[N] = {3, 2, 2, 4, 3, 2};

// Previous operation (-1 means none)
int previous[N] = {-1, 0, -1, 2, -1, 4};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int start = value;
    int end = start + duration[index];

    // Check scheduling time limit
    if (end > M)
        return false;

    // Check precedence constraint
    int p = previous[index];

    if (p != -1)
    {
        int previousEnd =
            assignment[p] + duration[p];

        if (start < previousEnd)
            return false;
    }

    // Check machine availability
    for (int i = 0; i < index; i++)
    {
        if (machine[index] == machine[i])
        {
            int oldStart = assignment[i];
            int oldEnd = oldStart + duration[i];

            // Same machine cannot run
            // two operations simultaneously
            if (start < oldEnd &&
                oldStart < end)
                return false;
        }
    }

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
    int makespan = 0;

    cout << "--- Job Scheduling ---\n";

    for (int i = 0; i < N; i++)
    {
        int end = assignment[i] + duration[i];

        cout << operations[i]
             << " | Machine " << machine[i] + 1
             << " | Start: " << assignment[i]
             << " | End: " << end << endl;

        makespan = max(makespan, end);
    }

    cout << "\nTotal Completion Time: "
         << makespan << endl;
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid job schedule!\n";

    return 0;
}