#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int M = 12;

string subjects[N] = {
    "AI", "CN", "DBMS", "OS", "ML"
};

// 1 means subjects have common students
int conflict[N][N] = {
    {0, 1, 1, 0, 1},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {0, 1, 1, 0, 0},
    {1, 0, 1, 0, 0}
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        if (conflict[index][i] == 1 &&
            assignment[i] == value)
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
    cout << "--- Examination Timetable ---\n";

    for (int i = 0; i < N; i++)
    {
        int day = assignment[i] / 4 + 1;
        int slot = assignment[i] % 4 + 1;

        cout << subjects[i]
             << " -> Day " << day
             << ", Slot " << slot << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid solution!\n";

    return 0;
}