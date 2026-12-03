#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 5;

string courses[N] = {
    "AI", "CN", "DBMS", "OS", "ML", "DAA"
};

int students[N] = {40, 50, 30, 60, 45, 35};

int capacity[M] = {40, 60, 50, 70, 45};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Check classroom capacity
    if (students[index] > capacity[value])
        return false;

    // Check whether classroom is occupied
    for (int i = 0; i < index; i++)
    {
        if (assignment[i] == value)
            return false;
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
    cout << "--- Classroom Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << courses[i]
             << " -> Classroom "
             << assignment[i] + 1
             << " | Students: " << students[i]
             << " | Capacity: "
             << capacity[assignment[i]]
             << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
    {
        cout << "No valid classroom allocation!\n";

        if (N > M)
            cout << "Insufficient classrooms.\n";
    }

    return 0;
}